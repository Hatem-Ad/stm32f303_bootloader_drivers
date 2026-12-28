# Hardware test report

- **Board:** STM32F3DISCOVERY (STM32F303VC)
- **Date:** 27 December 2026
- **Software:** commit `53fa9b7`
- **Method:** video of the LEDs, measured frame by frame (one image every 0.05 s)

## Results

| ID | Test | Expected | Observed | Result |
|---|---|---|---|---|
| HW-01 | The bootloader starts a valid application | Red (PE9) and blue (PE8) LEDs blink. Only the application drives the blue LED | Both LEDs blink | Pass |
| HW-02 | `SysTick_DelayMs(500)` in the application | 0.50 s between the red and the blue LED | 0.45 to 0.55 s | Pass |

HW-02 also shows that SysTick interrupts run in the application, and that the system clock is close to 64 MHz.

## Not tested on hardware yet

- The 5-second delay after a reset (not recorded in the video)
- Rejection of a missing or invalid application
- Update mode, started with the USER button
- UART messages

These results apply up to commit `18e4523`, which produces the same binaries. Later commits are not tested on the board yet.
