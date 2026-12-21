#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "BoardConfig.h"
#include "Clock.h"

namespace {
constexpr uint8_t kScreenWidth = 128;
constexpr uint8_t kScreenHeight = 64;
constexpr uint32_t kDebounceMs = 30;
constexpr uint32_t kFrameIntervalMs = 100;

Adafruit_SSD1306 display(kScreenWidth, kScreenHeight, &Wire, -1);
Clock clockState;
bool displayReady = false;
uint32_t lastFrame = 0;

struct ButtonState {
  uint32_t changedAt = 0;
  bool rawPressed = false;
  bool stablePressed = false;
};

ButtonState buttonStates[sizeof(board::kButtons) / sizeof(board::kButtons[0])];

bool pressed(uint8_t index, uint32_t now) {
  ButtonState& state = buttonStates[index];
  const bool down = digitalRead(board::kButtons[index]) == LOW;
  if (down != state.rawPressed) {
    state.rawPressed = down;
    state.changedAt = now;
  }
  if (now - state.changedAt < kDebounceMs || down == state.stablePressed) {
    return false;
  }
  state.stablePressed = down;
  return down;
}

void pollButtons(uint32_t now) {
  if (pressed(0, now)) {
    clockState.handle(ClockAction::SelectSetting, now);
  }
  if (pressed(1, now)) {
    clockState.handle(ClockAction::AdvanceHour, now);
  }
  if (pressed(2, now)) {
    clockState.handle(ClockAction::AdvanceMinute, now);
  }
  if (pressed(3, now)) {
    clockState.handle(
        clockState.ringing() ? ClockAction::DismissAlarm : ClockAction::ToggleAlarm,
        now);
  }
}

void drawCat(bool ringing) {
  constexpr uint16_t white = SSD1306_WHITE;
  display.drawCircle(104, 36, 15, white);
  display.drawTriangle(91, 30, 91, 17, 99, 24, white);
  display.drawTriangle(109, 24, 117, 17, 117, 30, white);
  display.fillTriangle(94, 22, 108, 8, 117, 22, white);
  display.fillRoundRect(92, 20, 27, 4, 2, white);
  display.fillCircle(108, 8, 3, white);
  display.fillCircle(99, 34, ringing ? 2 : 1, white);
  display.fillCircle(109, 34, ringing ? 2 : 1, white);
  display.drawLine(101, 40, 104, 42, white);
  display.drawLine(104, 42, 107, 40, white);
  display.drawFastHLine(86, 38, 9, white);
  display.drawFastHLine(113, 38, 9, white);
}

void printTime(uint16_t minutes) {
  const uint8_t hours = minutes / 60;
  const uint8_t minute = minutes % 60;
  if (hours < 10) {
    display.print('0');
  }
  display.print(hours);
  display.print(':');
  if (minute < 10) {
    display.print('0');
  }
  display.print(minute);
}

void render() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 4);
  display.print(clockState.settingAlarm() ? F("SET ALARM") : F("CLOCK"));
  display.setTextSize(2);
  display.setCursor(0, 21);
  if (!clockState.settingAlarm() && !clockState.timeSet()) {
    display.print(F("--:--"));
  } else {
    printTime(clockState.settingAlarm() ? clockState.alarmMinute() : clockState.minuteOfDay());
  }
  display.setTextSize(1);
  display.setCursor(0, 54);
  if (clockState.ringing()) {
    display.print(F("WAKE UP!  BTN4 STOP"));
  } else {
    display.print(clockState.alarmEnabled() ? F("ALARM ON  ") : F("ALARM OFF "));
    printTime(clockState.alarmMinute());
  }
  drawCat(clockState.ringing());
  display.display();
}

void updateAlert(uint32_t now) {
  static bool wasRinging = false;
  const bool ringing = clockState.ringing();
  digitalWrite(LED_BUILTIN, ringing && (now / 250) % 2 == 0 ? HIGH : LOW);
  if (board::kPiezoPin >= 0 && ringing != wasRinging) {
    if (ringing) {
      tone(board::kPiezoPin, 1047, Clock::kRingDurationMs);
    } else {
      noTone(board::kPiezoPin);
    }
  }
  wasRinging = ringing;
}
}

void setup() {
  for (uint8_t pin : board::kButtons) {
    pinMode(pin, INPUT_PULLUP);
  }
  pinMode(LED_BUILTIN, OUTPUT);
  Wire.begin();
  Wire.beginTransmission(board::kOledAddress);
  if (Wire.endTransmission() == 0) {
    displayReady = display.begin(SSD1306_SWITCHCAPVCC, board::kOledAddress, true, false);
  }
  clockState.begin(millis());
  if (displayReady) {
    render();
  }
}

void loop() {
  const uint32_t now = millis();
  clockState.tick(now);
  pollButtons(now);
  updateAlert(now);
  if (displayReady && now - lastFrame >= kFrameIntervalMs) {
    lastFrame = now;
    render();
  }
}
