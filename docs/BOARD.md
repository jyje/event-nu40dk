# NU-40 DK board features

**English** / [한국어](BOARD-ko.md)

| Feature | What the board offers | Where to start |
| --- | --- | --- |
| Processor and memory | Nordic nRF52840, 64 MHz Arm Cortex-M4F, 1 MB flash, and 256 KB RAM. The Arduino application has less memory available because the Bluetooth stack and bootloader reserve space. | [Nordic nRF52840 specifications](https://www.nordicsemi.com/products/nrf52840) |
| Onboard controls | Four user LEDs on P0.13–P0.16 and four buttons on P0.11, P0.12, P0.24, and P0.25. | [Blink](../demos/NU40DKBlink/NU40DKBlink.ino) checks an LED. Santa Cat Radio uses all four buttons for playback. |
| USB and debugging | USB data for firmware upload and serial logs. The SWD header provides debugger access. | [Arduino setup](SETUP.md) and [NUCODE's USB and pinout guide](https://nucode.gitbook.io/nuseries/dks/nu-40-dk) |
| Bluetooth Low Energy | A BLE peripheral can advertise services and exchange commands and state with a central device. | [Santa Cat Radio](../README.md#santa-cat-radio) uses BLE to select and stop songs, report playback state, and set buzzer volume. |
| Sensor and display interfaces | GPIO, 12-bit ADC, PWM, I²C, SPI, and UART. The default I²C/Qwiic pins are P0.26 (SDA) and P0.27 (SCL). | Add an I²C sensor or display. The karaoke sketch uses different pins for its software I²C bus. |
| Other radio modes | The nRF52840 supports Bluetooth Mesh, IEEE 802.15.4, Thread, Zigbee, and NFC-A. Each use requires the appropriate stack or hardware. | The sketches in this repository demonstrate BLE. See [Nordic's radio and protocol overview](https://www.nordicsemi.com/products/nrf52840). |

## Workshop projects

- [Wokwi gift box](WOKWI.md) simulates the external OLED and buzzer with messages entered over serial.
- [Christmas Karaoke](../src/ChristmasKaraoke/ChristmasKaraoke.ino) uses an external SSD1306 OLED at I²C address `0x3C` on P0.28 (SDA) and P0.03 (SCL), plus a passive piezo buzzer driven by PWM on P0.04. Match wiring to the sketch you upload.
- [Santa Cat Clock](../src/SantaCatClock/SantaCatClock.ino) is a separate OLED clock prototype that uses `millis()` for elapsed time.

Use 3.3 V GPIO logic. Check the [official pin layout](https://nucode.gitbook.io/nuseries/dks/nu-40-dk#pin-layout) for your board revision before wiring a peripheral. The [NU-40 DK knowledge guide](NU40_DK_AI_Knowledge_Guide_ko.md) has further pin and troubleshooting details in Korean.
