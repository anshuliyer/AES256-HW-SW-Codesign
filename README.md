# AES-128 Hardware/Software Co-Design Engine

Hardware/Software co-design implementation of the **AES-128 (FIPS-197)** cryptographic engine running on the **Tang Nano 4K** (Gowin GW1NSR-LV4CQN48PC6/I5) featuring an **ARM Cortex-M3** processor hard core coupled with 4.6K LUT FPGA fabric.

---

## Architecture Overview

```
 +-------------------------------------------------------+
 |               Tang Nano 4K (GW1NSR-4C)                |
 |                                                       |
 |  +--------------------+         +------------------+  |
 |  |   ARM Cortex-M3    |         |   FPGA Fabric    |  |
 |  |   (Hard Core)      |<======= |   (4.6K LUTs)    |  |
 |  |                    |  AMBA   |                  |  |
 |  | - SysTick Profiler |  APB2   | - APB Bus Slave  |  |
 |  | - UART Driver      |         | - Accelerator    |  |
 |  | - AES Firmware     |         |   Registers      |  |
 |  +--------------------+         +------------------+  |
 |            |                               |          |
 +------------|-------------------------------|----------+
              v                               v
         UART Serial                     Active-Low LED
       (Base 0x40000000)                  (GPIO Pin 10)
```

### Memory Map
* **APB2 Hardware Expansion Slot 1:** `0x40002400`
* **GPIO Controller:** `0x40010000` (Data: `0x40010004`, Output Enable: `0x40010010`)
* **UART0 Controller:** `0x40000000`
* **SysTick Timer:** `0xE000E010`

---

## Project Structure

* `firmware/`
  * `crypto/`: FIPS-197 AES implementation (`aes.c`, `aes.h`), C23 test runner (`crypto_test.c`, `crypto_test.h`).
  * `uart/`: Bare-metal UART drivers.
  * `main.c`: Test runner and GPIO indicator logic.
  * `startup.s`: Cortex-M3 reset vector and stack initialization.
  * `linker.ld`: Flash (`0x00000000`) and SRAM (`0x20000000`) layout.
* `bins/`
  * `payload.bin`: 16-byte NIST test vector plaintext.
* `src/`
  * `top.v`: Top-level SoC integrating `Gowin_EMPU_Top` with custom APB peripherals.
  * `gowin_empu/`: Gowin EMPU (Cortex-M3 hard core) wrapper and configuration.
  * `tangnano4k.cst`: Physical pin constraints (LED on Pin 10, Clock on Pin 45).
* `impl/`
  * Pre-built Gowin bitstream (`hasher.fs`).

---

## Building and Flashing

### Prerequisites
* `arm-none-eabi-gcc` toolchain (GCC 16+ for C23 `#embed` support)
* `openFPGALoader`
* Gowin EDA (for synthesizing FPGA bitstream from `src/`)

### Compile Firmware
```bash
make
```

### Flash Bitstream & Firmware to Tang Nano 4K
```bash
make flash
```
