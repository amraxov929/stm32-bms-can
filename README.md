# STM32 BMS CAN Reader

Firmware for an **STM32F103C8T6 (Blue Pill)** that connects to the CAN bus of a lithium battery's BMS (Battery Management System) and reads its messages. The target is a 51.2 V / 100 Ah LFP battery pack (16 cells in series) whose inverter port speaks **CAN 2.0 at 500 kbps**.

> **Status: work in progress.** The firmware currently works as a **CAN sniffer**: it receives every frame on the bus and prints it over UART. Decoding frames into battery data (`BYS_Veri_Ayrikla()`) is not implemented yet.

## What it does

- Initializes CAN1 at 500 kbps with an accept-all filter (standard and extended IDs)
- Receives frames in the `RX FIFO0` interrupt
- Prints each frame to USART1 as text:
  ```
  IDE:0 ID:0x00000351 D:12 34 56 78 9A BC DE F0
  ```
  (`IDE:0` = 11-bit standard ID, `IDE:1` = 29-bit extended ID)
- Blinks the on-board LED (PC13) once frames have been received
- Defines a `BYS_Veri_t` structure for the decoded data: pack voltage, current, SOC, min/max cell voltage, min/max temperature and 16 cell voltages

## Hardware

| Item | Details |
|---|---|
| MCU | STM32F103C8T6, 72 MHz (8 MHz HSE × 9) |
| CAN transceiver | Any 3.3 V-compatible CAN transceiver module (e.g. SN65HVD230) |
| CAN pins | PB8 = CAN_RX, PB9 = CAN_TX (remapped) |
| UART | USART1, PA9 = TX, PA10 = RX, 115200 8N1 |
| LED | PC13 |

CAN bit timing: APB1 36 MHz, prescaler 4, BS1 = 15 TQ, BS2 = 2 TQ → 500 kbps, sample point ≈ 89 %.

## Wiring

```
Battery PCS port (CAN_H / CAN_L) ──► CAN transceiver ──► PB8 (RX) / PB9 (TX)
STM32 PA9 (TX) ──► USB-UART adapter RX ──► PC serial terminal (115200 baud)
```

Make sure the CAN bus is terminated with 120 Ω at both ends.

## Building and flashing

1. Open the project in **STM32CubeIDE** (File → Import → Existing Projects into Workspace).
2. Build the `Debug` configuration.
3. Flash with an ST-Link.
4. Open a serial terminal on the USB-UART adapter at 115200 baud and watch the frames.

> **Note:** The current CubeMX configuration disables the SWD debug pins (`__HAL_AFIO_REMAP_SWJ_DISABLE`). After the first flash, connect the ST-Link with **"Connect under reset"**, or set *SYS → Debug* to *Serial Wire* in `bms_project.ioc` and regenerate the code.

## Project layout

| Path | Description |
|---|---|
| `Core/Src/BMS_Parser.c` | CAN setup, receive interrupt, UART output, parser stub |
| `Core/Inc/BMS_Parser.h` | `BYS_Veri_t` data structure and sniffer variables |
| `Core/Src/main.c` | Peripheral initialization and main loop |
| `bms_project.ioc` | STM32CubeMX configuration |
| `Drivers/` | STM32F1 HAL and CMSIS (from STMicroelectronics) |

## Roadmap

- [ ] Capture and identify the CAN IDs sent by the battery
- [ ] Implement `BYS_Veri_Ayrikla()` to decode voltage, current, SOC, temperature and cell data
- [ ] Move UART printing out of the interrupt (ring buffer) to avoid dropping frames
- [ ] Use DLC when printing frames, mark shared variables `volatile`
- [ ] Bus-off recovery and an option for silent (listen-only) mode

## License

The STM32 HAL and CMSIS drivers in `Drivers/` are © STMicroelectronics and ARM, under their own licenses (see the `LICENSE.txt` files in each folder).
