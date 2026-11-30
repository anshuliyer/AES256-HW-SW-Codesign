# Toolchain
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

# Paths
FW_DIR   = firmware
BUILD_DIR = $(FW_DIR)/build

# Flags
CFLAGS   = -mcpu=cortex-m3 -mthumb -O1 -nostdlib -Wall -ffreestanding -I$(FW_DIR)/uart -I$(FW_DIR)/crypto
LDFLAGS  = -T $(FW_DIR)/linker.ld

# Sources & Output
SRCS     = $(FW_DIR)/startup.s $(FW_DIR)/main.c $(FW_DIR)/uart/uart.c $(FW_DIR)/crypto/aes.c $(FW_DIR)/crypto/crypto_test.c
ELF      = $(BUILD_DIR)/app.elf
BIN      = app.bin
BITSTREAM = impl/pnr/hasher.fs

.PHONY: all clean detect flash

all: $(BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(ELF): $(SRCS) $(FW_DIR)/linker.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "Firmware binary generated successfully: $@"

# Flash firmware and bitstream directly to Tang Nano 4K
flash: $(BIN)
	openFPGALoader -b tangnano4k -f --mcufw $(BIN) $(BITSTREAM)

# Detect Tang Nano 4K on USB
detect:
	openFPGALoader -b tangnano4k --detect

clean:
	rm -rf $(BUILD_DIR) $(BIN)
