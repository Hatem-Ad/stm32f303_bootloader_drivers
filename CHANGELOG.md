# Changelog

Baselines are Git tags. The newest one is first.

## Unreleased

- Application check moved to a separate module, with 13 unit tests that run on the PC and in CI

## v1.2 (27 December 2026)

First baseline whose normal boot was tested on the STM32F3DISCOVERY board. See the [test report](docs/test-report.md).

- Fixed the GPIO base addresses, which pointed to the DMA and clock registers
- Fixed the jump to the application: NVIC cleared, stack and branch in one step
- Fixed the APB1 clock (32 MHz), the stack pointer check and the USER button logic
- Fixed the SRAM size in the linker scripts: 40 KB instead of 64 KB
- Added the GitHub Actions build, the PDS draft and the hardware test report
- Known limits: no CRC, and the UART update is not usable

## v1.1 (17 November 2025) and v1.0 (30 October 2025)

- First versions. Do not use them: the GPIO base addresses are wrong
