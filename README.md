# STM32F303 Bootloader

Bare-metal bootloader and register-level drivers for the STM32F303VC (Cortex-M4, STM32F3DISCOVERY board). Written in C and assembly, without the ST HAL.

At reset, the bootloader sets up the clock, checks that an application is present, and jumps to it. If the check fails, it stays in control, blinks an LED and reports the reason over UART.

## Status

Work in progress. Both images build with no warnings. **Normal boot works on the STM32F3DISCOVERY board** (27 December 2026). The other paths are not tested on hardware yet: see the [test report](docs/test-report.md).

| Feature | State |
|---|---|
| Clock setup: 64 MHz from the internal oscillator | Tested on the board |
| Application check: stack pointer, reset address, Thumb bit | Implemented |
| Jump to the application: interrupts off, NVIC cleared, VTOR and MSP set | Tested on the board |
| Boot messages over UART | Implemented |
| Firmware update over UART | Code present, not usable yet |
| Image integrity check (CRC) | Not implemented |
| Watchdog | Driver written, not used |
| Continuous integration: both images built on every push | Implemented |
| Unit tests on the PC: application check | Implemented (13 tests) |

Baselines: `v1.2` is the first one whose normal boot was tested on the board. Do not use `v1.0` and `v1.1`: their GPIO base addresses are wrong, and their linker scripts declare 64 KB of SRAM instead of 40 KB. See the [changelog](CHANGELOG.md).

This is a personal project. It is not certified and claims no DO-178C compliance.

## Memory map

| Region | Address range | Size |
|---|---|---|
| Bootloader | `0x08000000` to `0x08003FFF` | 16 KB (about 4 KB used) |
| Application | `0x08004000` to `0x0803FFFF` | 240 KB |
| SRAM | `0x20000000` to `0x20009FFF` | 40 KB |

## Boot sequence

1. `Reset_Handler` copies `.data` to RAM, clears `.bss`, then calls `SystemInit()` and `main()`.
2. `SystemInit()` sets the system clock to 64 MHz (HSI / 2 x 16).
3. `Bootloader_Init()` sets up the GPIOs, USART1 and a 1 ms SysTick.
4. After a fixed 5-second delay, the bootloader reads the USER button (PA0). Pressed means update mode, released means normal boot.
5. Normal boot: the bootloader checks the first two vectors of the application. The stack pointer must be inside the 40 KB SRAM and 8-byte aligned, and the reset address must be in the application area with the Thumb bit set.
6. If the check passes, `Bootloader_JumpToApp()` disables interrupts, stops SysTick and USART1, clears the NVIC, sets VTOR and MSP, and branches to the application.
7. If the check fails, the bootloader sends `BL: no valid app` and blinks the LED on PE9.

The application starts with interrupts disabled, so its `main()` must call `__enable_irq()` first.

## Build

Requires `arm-none-eabi-gcc` and `make`.

```bash
make            # build/Bootloader.elf and build/Bootloader.bin
make -C App     # App/App.elf and App/App.bin
make test       # unit tests, run on the PC with gcc
```

## Flash and run

Requires `st-flash` (stlink tools) and the on-board ST-LINK.

```bash
make flash                               # bootloader at 0x08000000
make -C App flash                        # demo application at 0x08004000
```

Boot messages are sent on USART1, PA9 (TX) and PA10 (RX), at 115200 baud, 8N1. Reading them requires a 3.3 V USB-UART adapter.

The demo application blinks the LEDs on PE8 and PE9 and sends `App running OK`.

## Repository layout

```
App/             Demo application (LED and UART), linked at 0x08004000
Bootloader/      Boot logic and entry point
Drivers/         GPIO, UART, FLASH, SysTick, RCC and watchdog drivers
startup/         Vector table, reset handler and clock setup
linker/          Linker scripts for the bootloader and the application
lib/CMSIS/       Register and core definitions
tests/           Unit tests that run on the PC
docs/            Product definition and reference list
Documentation/   Early PDS and SRD drafts
```

## Known limitations

- **UART update does not work yet, and entering update mode erases the current application.** The receive timeout is a loop count (well under 1 ms), so the transfer stops before the host can send data. There is also no framing, image size or acknowledgement.
- **There is no integrity check.** Only two vectors are checked, so a corrupted application with valid-looking vectors would still be started.
- A fixed 5-second delay runs at every boot.

## Roadmap

The project is being reworked in this order: product definition (PDS), architecture, high-level requirements, low-level requirements, code, tests.

- **v1, boot manager:** CRC32 image check, watchdog, safe state, and a portable core separated from the hardware layer.
- **v2, field update:** framed protocol with acknowledgements, and an update that survives a power loss.

## References

- ST documents and revisions: [docs/references.md](docs/references.md)
- Product definition (draft 0.2): [docs/PDS.md](docs/PDS.md)
- Hardware test report: [docs/test-report.md](docs/test-report.md)
- Early PDS and SRD drafts: [Documentation/](Documentation/)