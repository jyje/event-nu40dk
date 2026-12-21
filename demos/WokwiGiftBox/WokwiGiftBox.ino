#include <Adafruit_SSD1306.h>
#include <Wire.h>

constexpr uint8_t kOledWidth = 128;
constexpr uint8_t kOledHeight = 64;
constexpr uint8_t kOledAddress = 0x3C;
constexpr uint8_t kBuzzerPin = 8;
constexpr unsigned long kSerialBaud = 9600;
constexpr size_t kMaxMessageBytes = 84;

Adafruit_SSD1306 display(kOledWidth, kOledHeight, &Wire, -1);
bool displayReady = false;

uint8_t serialLine[kMaxMessageBytes];
size_t serialLength = 0;
bool serialOverflow = false;

// Call from loop() with a complete message from any transport.
bool showMessage(const uint8_t* bytes, size_t length) {
  if (!displayReady || length == 0 || length > kMaxMessageBytes) {
    return false;
  }

  for (size_t index = 0; index < length; ++index) {
    if (bytes[index] < 32 || bytes[index] > 126) {
      return false;
    }
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(F("CHRISTMAS DELIVERY"));
  display.drawFastHLine(0, 10, kOledWidth, SSD1306_WHITE);
  display.setCursor(0, 16);
  display.write(bytes, length);
  display.display();

  tone(kBuzzerPin, 1047, 160);
  return true;
}

void pollSerialInput() {
  while (Serial.available() > 0) {
    const int byte = Serial.read();
    if (byte == '\n') {
      if (serialOverflow) {
        Serial.println(F("Message too long. Use up to 84 characters."));
      } else if (serialLength > 0) {
        if (showMessage(serialLine, serialLength)) {
          Serial.println(F("Delivered"));
        } else {
          Serial.println(F("Use printable ASCII and check the OLED."));
        }
      }
      serialLength = 0;
      serialOverflow = false;
    } else if (byte != '\r') {
      if (serialLength < kMaxMessageBytes) {
        serialLine[serialLength++] = static_cast<uint8_t>(byte);
      } else {
        serialOverflow = true;
      }
    }
  }
}

void setup() {
  Serial.begin(kSerialBaud);
  displayReady = display.begin(SSD1306_SWITCHCAPVCC, kOledAddress);
  if (!displayReady) {
    Serial.println(F("OLED initialization failed."));
    return;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(true);
  display.setCursor(0, 0);
  display.println(F("CHRISTMAS GIFT BOX"));
  display.println(F("Waiting for a gift..."));
  display.display();
  Serial.println(F("Send a message of 1 to 84 printable ASCII characters."));
}

void loop() {
  pollSerialInput();
}
