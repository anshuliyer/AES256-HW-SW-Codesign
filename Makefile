CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

FW_DIR    = firmware
BUILD_DIR = $(FW_DIR)/build

CFLAGS    = -mcpu=cortex-m3 -mthumb -O1 -nostdlib -Wall -ffreestanding -I$(FW_DIR)/include
LDFLAGS   = -T $(FW_DIR)/src/linker.ld

SRCS      = $(FW_DIR)/src/startup.s \
            $(FW_DIR)/src/bl2.c \
            $(FW_DIR)/src/uart.c \
            $(FW_DIR)/src/aes.c \
            $(FW_DIR)/tests/crypto_encrypt_test.c \
            $(FW_DIR)/tests/crypto_decrypt_test.c

ELF       = $(BUILD_DIR)/app.elf
BIN       = app.bin
BITSTREAM = impl/pnr/hasher.fs

.PHONY: all clean detect flash

all: $(BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(ELF): $(SRCS) $(FW_DIR)/src/linker.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "Firmware binary generated successfully: $@"

flash: $(BIN)
	openFPGALoader -b tangnano4k -f --mcufw $(BIN) $(BITSTREAM)

detect:
	openFPGALoader -b tangnano4k --detect

clean:
	rm -rf $(BUILD_DIR) $(BIN)
