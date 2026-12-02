CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

FW_DIR    = firmware
TEST_DIR  = tests
BUILD_DIR = $(FW_DIR)/build

INCLUDES  = -I$(FW_DIR)/hal/includes \
            -I$(FW_DIR)/drivers/includes \
            -I$(FW_DIR)/crypto/includes \
            -I$(TEST_DIR)/fw_unittests/includes

CFLAGS    = -mcpu=cortex-m3 -mthumb -O1 -nostdlib -Wall -ffreestanding $(INCLUDES)
LDFLAGS   = -T $(FW_DIR)/src/linker.ld

SRCS      = $(FW_DIR)/src/startup.s \
            $(FW_DIR)/src/bl2.c \
            $(FW_DIR)/hal/otp.c \
            $(FW_DIR)/drivers/uart.c \
            $(FW_DIR)/drivers/delay.c \
            $(FW_DIR)/crypto/aes.c \
            $(TEST_DIR)/fw_unittests/crypto_encrypt_test.c \
            $(TEST_DIR)/fw_unittests/crypto_decrypt_test.c

ELF       = $(BUILD_DIR)/app.elf
BIN       = app.bin
BITSTREAM = impl/pnr/hasher.fs

LD_APP_DIR     = $(TEST_DIR)/ld_app
LD_APP_LDFLAGS = -T $(LD_APP_DIR)/linker.ld
LD_APP_SRCS    = $(LD_APP_DIR)/startup.s \
                 $(LD_APP_DIR)/ld_app.c
LD_APP_ELF     = $(BUILD_DIR)/ld_app.elf
LD_APP_BIN     = ld_app.bin

.PHONY: all ld_app clean detect flash

all: $(BIN)

ld_app: $(LD_APP_BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(ELF): $(SRCS) $(FW_DIR)/src/linker.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "Firmware binary generated successfully: $@"

$(LD_APP_ELF): $(LD_APP_SRCS) $(LD_APP_DIR)/linker.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LD_APP_LDFLAGS) $(LD_APP_SRCS) -o $@
	$(SIZE) $@

$(LD_APP_BIN): $(LD_APP_ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "Loadable app binary generated successfully: $@"

flash: $(BIN)
	openFPGALoader -b tangnano4k -f --mcufw $(BIN) $(BITSTREAM)

detect:
	openFPGALoader -b tangnano4k --detect

clean:
	rm -rf $(BUILD_DIR) $(BIN) $(LD_APP_BIN)
