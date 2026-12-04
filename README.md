Raspberry Pi Pico (RP2350 / RP2040) USB to dual UART Bridge
===========================================================

This program bridges the Raspberry Pi Pico HW UARTs to two independent USB CDC serial devices in order to behave like any other USB-to-UART Bridge controller. It has been modified from the source (see https://github.com/Noltari/pico-uart-bridge) in order to make both UART's available on the Waveshare RP2040-Zero and RP2350-Zero boards since the original would cause a conflict between UART0 and the WS2812 Neo Pixel LED. This change maintains compatibility with a traditional Raspberry Pi Pico board by making the changes to the pinout as shown below.

Raspberry Pi Pico / RP2040-Zero Pinout
--------------------------------------

| Raspberry Pi Pico GPIO | RP2040-Zero    | Function |
|:----------------------:|:--------------:|:--------:|
| GP12 (Pin 16)          | GP12 (12)      | UART0 TX |
| GP13 (Pin 17)          | GP13 (13)      | UART0 RX |
| GP4  (Pin 6)           | GP4  (4)       | UART1 TX |
| GP5  (Pin 7)           | GP5  (5)       | UART1 RX |

Support for the WS2812 is included so that the LED blinks as a serial data transfer indicator.

<img width="599" height="538" alt="Raspberry Pi Pico UART Pinout" src="https://github.com/user-attachments/assets/6196304a-8b8f-4552-98cc-114dfab2ed11" />
Credit: pinout.xyz

<img width="865" height="717" alt="RP2040-Zero-Pinout" src="https://github.com/user-attachments/assets/4b4f67f0-4c3e-4a1d-ae11-c0785241719f" />
Credit: Waveshare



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

