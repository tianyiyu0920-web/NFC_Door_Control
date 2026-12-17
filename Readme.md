# STM32F103 NFC Access Control System (PN532 SPI)

## Overview

This project implements a bare-metal NFC door access control system using an **STM32F103C8T6** as the SPI master and an **NXP PN532** as the SPI slave. Any **ISO/IEC 14443 Type A** card with a unique UID can be registered as an access key.

* **Capacity:** Up to **15** unique card UIDs stored in internal Flash.
* **Key Management:** Individual key deletion is not supported. Once storage is full, perform a factory reset via **Key Edit Mode** (see *Boot Modes* below).

---
## 3D View

| <img src="3D_PCB1_2026-12-17.png" width="400" /> |
<img src="3D_PCB1_2026-12-17_1.png" width="400" /> |

## Hardware & Toolchain

### Hardware Components
* **MCU:** STM32F103C8T6
* **NFC Module:** NXP PN532 (configured for SPI mode)
* **Display (Optional):** 0.96-inch I2C OLED (SH1106)

### Build & Flash Toolchain
* **Build System:** GNU Make
* **Compiler:** `arm-none-eabi-gcc`
* **Suite:** STM32CubeCLT

---

## System Architecture & Modules

| Module | Hardware / Peripheral | Description |
| :--- | :--- | :--- |
| **Status LED** | `PC13` (Active High / Low-side to GND) | On-board blue LED for system status indication. |
| **User Button** | `PA0` (Input, internal pull-down, to `3.3V`) | Push button used for boot mode selection and key management. |
| **Boot Modes** | `PA0` sampled on reset | **High (Pressed):** Enters *Key Edit Mode*.<br>**Low (Released):** Enters *Normal Mode*, polling for NFC cards every `500 ms` and triggering a programmable output on a valid match. |
| **SPI Interface** | `SPI1` (Mode 0: CPOL=0, CPHA=0) | Clocked at `1.125 MHz` (`72 MHz / 64`), LSB first, software NSS, polling-based (no SPI interrupt or DMA). |
| **PN532 NFC** | `SPI1` + `IRQ` (`EXTI`) | Configured in Normal Mode with IRQ enabled (`SAMConfiguration`: `0xD4 0x14 0x01 0x14 0x01`). Polls for a single ISO 14443 Type A card per cycle (`InListPassiveTarget`: `0xD4 0x4A 0x01 0x00`). |
| **Internal Flash** | Last 1 KB Page (`0x0800FC00` – `0x0800FFFF`) | Non-volatile NOR Flash erase/program interface for storing registered card UIDs. |
| **OLED Display** | I2C (`SH1106`) | Optional user interface for status and key-enrollment feedback. |
| **Precision Delay** | `TIM2` (Polling, no interrupt) | Hardware timer for high-precision delays. |
| **Watchdog** | `IWDG` (`1 s` timeout) | Independent watchdog to recover from system hangs. *Enabled in Normal Mode only.* |

---

## Wiring Diagram

![Wiring Diagram](Diagram.svg)

---

## Developer & Customization Guide

### 1. Customizing the Access-Granted Action
When a valid card UID is detected, the unlock/trigger logic can be customized in **`projects/main.c` (line 200)**:

```c
if (check_result == 1)
{
    /* Add your unlock/relay/signal trigger logic here */
}
else
{
    /* Optional: access denied feedback */
}
```

### 2. Adjusting the SPI Clock Frequency
The SPI clock is conservatively set to `1.125 MHz` (well below the PN532's `5 MHz` maximum). If a different prescaler is needed (exceeding `5 MHz` is not recommended), modify **`bsp/spi_pn532/spi_pn532.c` (line 38)**:

```c
SPI1->CR1 &= ~(7U << 3);
SPI1->CR1 |= (5U << 3);  // Prescaler /64 -> 1.125 MHz (at 72 MHz APB2)
```

### 3. Configuring Default Authorized Keys
Up to 15 card UIDs are stored in the last 1 KB Flash sector. One default UID (`0x0709E0C2U`) is pre-configured in **`projects/main.c` (line 17)**. You can add, modify, or remove default entries—just ensure `valid_key_number` matches the total count of initialized keys:

```c
const Key_Store_TypeDef Key_Store_Flash __attribute__((section(".user_key"), used)) = {
    .valid_key_number = 1,
    .key_store[0] = 0x0709E0C2U,
};
```

---

## User Manual

![User Manual](Diagram%201.svg)
## Quick Start: Build & Flash

### Prerequisites
Ensure the following tools from **STM32CubeCLT** are available in your system `PATH`:
* `make`
* `arm-none-eabi-gcc`
* `STM32_Programmer_CLI`

### 1. Build the Firmware
Run `make` from the project root directory:

```bash
make
```

For a clean rebuild:

```bash
make clean && make
```

### 2. Flash via ST-Link (SWD)
Connect an ST-Link debugger to the STM32F103C8T6 SWD pins (`SWDIO`, `SWCLK`, `GND`, `3.3V`), then run:

```bash
make flash
```

> **Note:** Flashing the `.elf`/`.hex` image preserves the exact memory layout, including the default authorized UID section (`.user_key`) located at `0x0800FC00`.