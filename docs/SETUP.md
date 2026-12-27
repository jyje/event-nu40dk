# Set up the NU-40 DK

**English** / [한국어](SETUP-ko.md)

## Before connecting the board

1. In Arduino IDE 2.x, open **Settings** or **Preferences** and add this URL to **Additional Boards Manager URLs**. [Official NU-40 DK setup guide](https://nucode.gitbook.io/nuseries/dks/nu-40-dk#arduino-ide-setup)

   ```text
   https://raw.githubusercontent.com/Nucode01/Adafruit_nRF52_Arduino/refs/heads/master/package_nuduino_index.json
   ```

2. In **Boards Manager**, search for `NUCODE` and install **NUBoards nRF52 by NUCODE** 1.0.1 or later. This project was verified with 1.0.2.
3. Open [NU40DKBlink.ino](../demos/NU40DKBlink/NU40DKBlink.ino). Select **Tools > Board > NUBoards nRF52 > NU40DK nRF52840**, then click **Verify**. You can compile without connecting a board or selecting a port.

## Install libraries for the OLED sketches

In Arduino IDE's **Library Manager**, install the libraries for the sketch you want to verify.

| Sketch | Libraries |
| --- | --- |
| [Christmas Karaoke](../src/ChristmasKaraoke/ChristmasKaraoke.ino) | **U8g2**. The NUBoards nRF52 package supplies the Bluefruit BLE library. |
| [Santa Cat Clock](../src/SantaCatClock/SantaCatClock.ino) | **Adafruit SSD1306**, with **Adafruit GFX Library** and **Adafruit BusIO**. |

Blink uses the board package alone. For the Arduino Uno simulation, Wokwi reads the [gift box library list](../demos/WokwiGiftBox/libraries.txt).

## At the workshop

1. Connect the board with a USB data cable and select its port under **Tools > Port**.
2. Click **Upload** and check that the onboard LED changes state about once per second.
3. Change `kBlinkIntervalMs` to `250`, upload again, and compare the blink rates. [Workshop log (Korean)](../WORKSHOP.md#현장-체크리스트)

## Troubleshooting

- On an Apple Silicon Mac, check that Rosetta is installed if Verify reports `bad CPU type in executable`. The macOS compiler in NUBoards nRF52 1.0.2 is built for Intel. [Apple's Rosetta guide](https://support.apple.com/en-us/102527)
- If `adafruit-nrfutil` reports `permission denied` on macOS, use `chmod u+x` on that executable in the installed board package, then try Verify again. [Pre-workshop verification (Korean)](../WORKSHOP.md#사전-준비-및-blink-검증)
- If the port is missing, check that the USB cable carries data. If the port still does not appear, press RESET twice quickly to enter bootloader mode and check the port list again. If upload fails, check the selected board and port. [Official NU-40 DK troubleshooting](https://nucode.gitbook.io/nuseries/dks/nu-40-dk#troubleshooting)

## Workshop references

- [NUCODE's 20-minute setup tutorial](https://www.hackster.io/nucode_korea/start-here-get-your-nu40-dk-running-in-20-minutes-d99f22)
