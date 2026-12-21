# Bluetooth gift box preflight in Wokwi

The simulator uses an Arduino Uno, a 128×64 I²C SSD1306 OLED, and a piezo buzzer. Serial messages stand in for incoming BLE messages.

**English** / [한국어](WOKWI-ko.md)

## Run in the browser

1. Open a [new Arduino Uno simulation](https://wokwi.com/projects/new/arduino-uno). Replace `sketch.ino` with [WokwiGiftBox.ino](../demos/WokwiGiftBox/WokwiGiftBox.ino) and replace the diagram tab with [diagram.json](../demos/WokwiGiftBox/diagram.json).
2. In Wokwi's Library Manager, add **Adafruit SSD1306**, **Adafruit GFX Library**, and **Adafruit BusIO** as listed in [libraries.txt](../demos/WokwiGiftBox/libraries.txt).
3. Start the simulation. Type `Merry Christmas!` in the Serial Monitor and press Enter. The OLED should display the message, the buzzer should beep once, and the monitor should print `Delivered`. Send a second message to replace the first.

Each line can contain 1 to 84 printable ASCII characters. The OLED's built-in font supports this demo's ASCII text. Empty lines are ignored. Long lines or unsupported characters leave the last message on screen.

## Run locally with Wokwi for VS Code

Open [the demo directory](../demos/WokwiGiftBox/) as the VS Code workspace. Install Arduino CLI, the Arduino AVR board package, and the Wokwi extension. From the workspace directory, run:

```sh
arduino-cli lib install "Adafruit SSD1306"
arduino-cli compile --fqbn arduino:avr:uno --build-path build .
```

Run **Wokwi: Start Simulator**. [wokwi.toml](../demos/WokwiGiftBox/wokwi.toml) locates the compiled firmware. [Wokwi project configuration](https://docs.wokwi.com/vscode/project-config)

## Switch to NU-40 DK BLE on site

- Keep `showMessage(bytes, length)` as the entry point for a complete message. It updates the OLED and starts the beep. Select **NU40DK nRF52840** for the physical build.
- Replace `Serial.begin()` and `pollSerialInput()` with the BLE receiver setup and message polling. If BLE writes arrive in chunks, assemble them first according to the phone app's framing. Copy complete messages into a buffer or queue and call `showMessage()` from `loop()`, outside the BLE callback.
- The diagram is for the **virtual Uno**. Check the kit OLED's controller and I²C address, the buzzer type, and the NU-40 DK wiring. Adjust the pin and address constants for matching SSD1306 and piezo hardware. A different display or buzzer can require a driver adjustment.
