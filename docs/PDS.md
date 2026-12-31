# Product Definition Specification (PDS)

- **Product:** STM32 custom bootloader
- **Version:** draft 0.2, 30 December 2026
- **Author:** Hatem Adouani

This document defines what the product must do and why. The architecture, the high-level requirements (HLR) and the low-level requirements (LLR) will be derived from it.

Sections 2, 4, 5 and 9 are drafted. Still to be written: 1 Purpose, 3 Target hardware and portability, 6 Non-functional needs, 7 Interfaces, 8 Assumptions and constraints, 10 Phasing and baselines, 11 References.

## 2. Product overview

An embedded application runs from flash memory. If its image is missing, incomplete or corrupted, the processor can still try to run it, with unpredictable results.

The product is a small bootloader that runs first after every reset. It checks the application and starts it only if the check passes. Otherwise it stays in a safe state and reports the reason.

The bootloader that ST stores in system memory does not cover this need. It can load firmware when the board is started in that mode, but it does not check the application at each normal start. Its source code is also not available for review.

The first target is the STM32F303VC on the STM32F3DISCOVERY board. The goal is to move to another STM32 by replacing only the hardware layer.

The product has two users:

- the developer who integrates the bootloader into a board;
- the reviewer who must be able to trace each need to a requirement, to the code and to a test.

## 3. Target hardware and portability

| Item | Value | Used by the project | Source |
|---|---|---|---|
| Board | STM32F3DISCOVERY | Yes | UM1570 |
| Chip | STM32F303VC | Yes | DS9118 |
| Core | Arm Cortex-M4 with FPU (ARMv7E-M) | FPU not used | PM0214 |
| Flash | 256 KB, 2 KB pages | 16 KB bootloader, 240 KB application | DS9118; RM0316, flash memory |
| SRAM | 40 KB, `0x20000000` to `0x20009FFF` | Yes | RM0316, memory map |
| CCM SRAM | 8 KB, `0x10000000` to `0x10001FFF` | No: the DMA cannot access it | RM0316, memory map |
| System clock | 72 MHz maximum | 64 MHz | DS9118, operating conditions |
| APB1 clock | 36 MHz maximum | 32 MHz | DS9118, operating conditions |
| APB2 clock | 72 MHz maximum | 64 MHz | DS9118, operating conditions |

To move to another STM32:

- **What changes:** register headers, drivers, vector table, clock setup, linker scripts, and the memory limits in `AppCheck.h`.
- **What stays:** the boot sequence, the rules in `AppCheck.c` and their unit tests.

## 4. Operating modes

| Mode | Entered when | What the bootloader does | Left when |
|---|---|---|---|
| Startup | The processor leaves reset | Sets the clock, the LED, the serial link and the time base | The hardware is ready |
| Application check | Startup is finished | Checks the application image | The image is accepted or rejected |
| Safe state | The image is rejected | Blinks the LED, reports the reason and never runs the application | The processor is reset |
| Handover | The image is accepted | Disables interrupts, stops its peripherals and selects the application's vector table and stack | The application starts |

Version 2 will add an update mode.

## 5. Functional needs

| ID | Need | Version |
|---|---|---|
| PDS-F-01 | The bootloader shall run first after every reset. | v1 |
| PDS-F-02 | The bootloader shall start the application only if its image is present, complete and uncorrupted. | v1 |
| PDS-F-03 | The bootloader shall hand over the processor in a defined state: interrupts disabled, the peripherals it used stopped, and the application's vector table selected. | v1 |
| PDS-F-04 | If the application is rejected, the bootloader shall stay in a safe state and shall not run the rejected code. | v1 |
| PDS-F-05 | The bootloader shall show its state on an LED, and shall report the boot result and the reason for any rejection over a serial link. | v1 |
| PDS-F-06 | The processor shall be reset if the boot sequence blocks. | v1 |
| PDS-F-07 | The bootloader shall install a new application without a debug probe. | v2 |
| PDS-F-08 | If an update is interrupted, including by a power loss, the bootloader shall not start an incomplete application and shall accept a new update. | v2 |

How each need is met (type of CRC, watchdog, message format) is decided in the HLR, not here.

## 9. Out of scope

- **Firmware update in v1.** The application is programmed with the ST-LINK probe.
- **Image signature and encryption.** The bootloader detects accidental corruption, not a malicious image.
- **Read-out protection and debug port locking.** The integrator sets them.
- **ST HAL and RTOS.** The bootloader uses neither.
- **Certification.** The project applies DO-178C principles as an exercise and claims no compliance.
