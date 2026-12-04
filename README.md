Raspberry Pi Pico USB-UART Bridge
=================================

This program bridges the Raspberry Pi Pico HW UARTs to two independent USB CDC serial devices in order to behave like any other USB-to-UART Bridge controller. It has been modified from the source in order to make both UART's available on the Waveshare RP2040-Zero board since the original would cause a conflict between UART0 and the WS2812 Neo Pixel LED. This change maintains compatibility with a traditional Raspberry Pi Pico board by making the changes to the pinout as shown below.

Raspberry Pi Pico / RP2040-Zero Pinout
--------------------------------------

| Raspberry Pi Pico GPIO | RP2040-Zero    | Function |
|:----------------------:|:--------------:|:--------:|
| GP12 (Pin 16)          | GP12 (12)      | UART0 TX |
| GP13 (Pin 17)          | GP13 (13)      | UART0 RX |
| GP4  (Pin 6)           | GP4  (4)       | UART1 TX |
| GP5  (Pin 7)           | GP5  (5)       | UART1 RX |

<img width="599" height="538" alt="Raspberry Pi Pico UART Pinout" src="https://github.com/user-attachments/assets/6196304a-8b8f-4552-98cc-114dfab2ed11" />
Credit: pinout.xyz

<img width="865" height="717" alt="RP2040-Zero-Pinout" src="https://github.com/user-attachments/assets/4b4f67f0-4c3e-4a1d-ae11-c0785241719f" />
Credit: Waveshare


Build for Raspberry Pi Pico / Pico 2
------------------------------------

Prerequisites:
- CMake
- ARM GCC toolchain (e.g. `arm-none-eabi-gcc`)
- Python 3

Build steps:
1. Initialize submodules if you haven't already:
   - `git submodule update --init --recursive`
2. Run the build script (defaults to Pico 1):
   - `./build.sh`

The `.uf2` output will be created at `build/uart_bridge.uf2`.

Board override:
- To build for Pico 2, set `PICO_BOARD`:
  - `PICO_BOARD=pico2 ./build.sh`

Prebuilt UF2 files
------------------

GitHub Actions builds a UF2 for each supported board on every push. Open the
latest run under the repository's **Actions** tab and download from
**Artifacts**:
- `uart_bridge-pico`: Raspberry Pi Pico (RP2040)
- `uart_bridge-pico2`: Raspberry Pi Pico 2 (RP2350)
- `uart_bridge-waveshare-rp2350-zero`: Waveshare RP2350-Zero, with the
  WS2812 activity LED on GP16

WS2812 RGB activity LED (e.g. Waveshare RP2350-Zero)
----------------------------------------------------

Boards with a WS2812 RGB LED can use it as a serial activity indicator:

| LED colour | Meaning |
|:----------:|:--------|
| Red        | Data transmitted (USB host to UART TX pin) |
| Green      | Data received (UART RX pin to USB host) |
| Yellow     | TX and RX at the same moment |
| Off        | No USB serial port open, or no activity |

Each burst of traffic flashes the LED for about 40 ms, followed by a 40 ms
dark gap, so continuous traffic shows as a steady blink. When no serial
terminal has the port open the LED stays off.

Enable it by passing the LED's GPIO as `WS2812_PIN` (GP16 on the
RP2350-Zero):
- `PICO_BOARD=pico2 WS2812_PIN=16 ./build.sh`

If your SDK has the `waveshare_rp2350_zero` board definition, it is
enabled automatically:
- `PICO_BOARD=waveshare_rp2350_zero ./build.sh`

Without `WS2812_PIN`, the firmware behaves as before and drives the plain
LED on GP25 (lit while a serial port is open). The WS2812 uses GP16, which
does not conflict with the UART pins above. Brightness (`WS2812_BRIGHTNESS`,
default 32/255) and colour order (`WS2812_RGB_ORDER`) can be changed at the
top of `ws2812.h`. If you switch between WS2812 and non-WS2812 builds in the
same build directory, delete `build/<board>` first so CMake picks up the change.
