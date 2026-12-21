#include <Arduino.h>
#include <HardwarePWM.h>
#include <U8g2lib.h>
#include "SantaCat.h"
#include "KaraokeBle.h"

// NU40DK pin numbers are the nRF52840 GPIO numbers for port 0.
// Probed on the connected board: 0x3C ACKs only with this wiring.
constexpr uint8_t OLED_SCL = 3;   // P0.03
constexpr uint8_t OLED_SDA = 28;  // P0.28
constexpr uint8_t BUZZER   = 4;   // P0.04, KY-006 S pin
constexpr uint8_t BUTTONS[] = {11, 12, 24, 25}; // Four user buttons; reset is separate
constexpr uint8_t NYAN_BUTTON = 3;

// Software I2C avoids the NU40DK Wire driver's unbounded wait on a stalled bus.
U8G2_SSD1306_128X64_NONAME_F_SW_I2C oled(U8G2_R0, OLED_SCL, OLED_SDA, U8X8_PIN_NONE);

constexpr uint16_t C5 = 523, D5 = 587, E5 = 659, F5 = 698, G5 = 784;
constexpr uint16_t BEAT = 290;
struct Note {
  uint16_t hz;
  uint16_t ms;
  uint8_t line;
};

// Jingle Bells chorus. A short silent gap makes repeated notes distinct.
const Note jingleBells[] = {
  {E5,BEAT,0},{E5,BEAT,0},{E5,BEAT*2,0},
  {E5,BEAT,0},{E5,BEAT,0},{E5,BEAT*2,0},
  {E5,BEAT,1},{G5,BEAT,1},{C5,BEAT,1},{D5,BEAT,1},{E5,BEAT*2,1},
  {F5,BEAT,2},{F5,BEAT,2},{F5,BEAT,2},{F5,BEAT,2},{F5,BEAT,2},
  {E5,BEAT,2},{E5,BEAT,2},{E5,BEAT/2,2},{E5,BEAT/2,2},
  {D5,BEAT,3},{D5,BEAT,3},{E5,BEAT,3},{D5,BEAT*2,3},{G5,BEAT*2,3},
  {E5,BEAT,0},{E5,BEAT,0},{E5,BEAT*2,0},
  {E5,BEAT,0},{E5,BEAT,0},{E5,BEAT*2,0},
  {E5,BEAT,1},{G5,BEAT,1},{C5,BEAT,1},{D5,BEAT,1},{E5,BEAT*2,1},
  {F5,BEAT,2},{F5,BEAT,2},{F5,BEAT,2},{F5,BEAT,2},{F5,BEAT,2},
  {E5,BEAT,2},{E5,BEAT,2},{E5,BEAT,2},{G5,BEAT,2},
  {G5,BEAT,3},{F5,BEAT,3},{D5,BEAT,3},{C5,BEAT*2,3}
};
const char *const jingleLyrics[] = {
  "징글벨 징글벨",
  "종소리 울려",
  "하얀 눈길 달리며",
  "즐거운 성탄절"
};

// Joy to the World, first phrase and cadence.
const Note joyToWorld[] = {
  {G5,BEAT*2,0},{F5,BEAT,0},{E5,BEAT*2,0},{D5,BEAT,0},{C5,BEAT*2,0},
  {D5,BEAT,1},{E5,BEAT,1},{F5,BEAT,1},{F5,BEAT,1},{G5,BEAT*2,1},
  {G5,BEAT,2},{G5,BEAT,2},{F5,BEAT,2},{E5,BEAT,2},{D5,BEAT*2,2},
  {C5,BEAT,3},{D5,BEAT,3},{E5,BEAT,3},{D5,BEAT,3},{C5,BEAT*2,3}
};
const char *const joyLyrics[] = {
  "기쁘다 구주 오셨네", "온 세상 즐거워", "하늘과 땅이 노래해", "성탄을 축하해"
};

// We Wish You a Merry Christmas, opening melody.
const Note weWishYou[] = {
  {C5,BEAT,0},{F5,BEAT,0},{F5,BEAT/2,0},{G5,BEAT/2,0},{F5,BEAT/2,0},{E5,BEAT/2,0},{D5,BEAT*2,0},
  {D5,BEAT,1},{G5,BEAT,1},{G5,BEAT/2,1},{G5,BEAT/2,1},{F5,BEAT/2,1},{E5,BEAT/2,1},{C5,BEAT*2,1},
  {C5,BEAT,2},{G5,BEAT,2},{G5,BEAT/2,2},{F5,BEAT/2,2},{E5,BEAT/2,2},{D5,BEAT/2,2},{C5,BEAT*2,2},
  {C5,BEAT,3},{D5,BEAT,3},{G5,BEAT,3},{E5,BEAT,3},{F5,BEAT*2,3}
};
const char *const wishLyrics[] = {
  "메리 크리스마스", "행복한 성탄절", "모두 함께 노래해", "새해도 행복해"
};

// Nyan Cat hook, transposed up an octave for the piezo.
// Reference: https://hackaday.io/project/7860-nyan-board/log/25930-melody
constexpr uint16_t B5 = 988, CS6 = 1109, D6 = 1175, DS6 = 1245, FS6 = 1480, GS6 = 1661;
constexpr uint16_t NYAN_STEP = 94;
const Note nyanCat[] = {
  {FS6,NYAN_STEP*2,0},{GS6,NYAN_STEP*2,0},{DS6,NYAN_STEP,0},{DS6,NYAN_STEP,0},
  {0,NYAN_STEP,0},{B5,NYAN_STEP,0},{D6,NYAN_STEP,0},{CS6,NYAN_STEP,0},
  {B5,NYAN_STEP,0},{0,NYAN_STEP,0},{B5,NYAN_STEP*2,0},{CS6,NYAN_STEP*2,0},
  {D6,NYAN_STEP*2,1},{D6,NYAN_STEP,1},{CS6,NYAN_STEP,1},{B5,NYAN_STEP,1},
  {CS6,NYAN_STEP,1},{DS6,NYAN_STEP,1},{FS6,NYAN_STEP,1},{GS6,NYAN_STEP,1},
  {DS6,NYAN_STEP,1},{FS6,NYAN_STEP,1},{CS6,NYAN_STEP,1},{DS6,NYAN_STEP,1},
  {B5,NYAN_STEP,1},{CS6,NYAN_STEP,1},{B5,NYAN_STEP,1},
};
const char *const nyanCaptions[] = {"무지개 고양이", "다시 누르면 멈춰요"};

struct Carol {
  const Note *notes;
  size_t count;
  const char *const *lyrics;
  const char *title;
};
const Carol carols[] = {
  {jingleBells, sizeof(jingleBells)/sizeof(Note), jingleLyrics, "JINGLE BELLS"},
  {weWishYou, sizeof(weWishYou)/sizeof(Note), wishLyrics, "WE WISH YOU"},
  {joyToWorld, sizeof(joyToWorld)/sizeof(Note), joyLyrics, "JOY TO WORLD"},
  {nyanCat, sizeof(nyanCat)/sizeof(Note), nyanCaptions, "NYAN CAT"}
};
constexpr uint8_t CAROL_COUNT = sizeof(carols) / sizeof(carols[0]);

bool playing = false;
bool bleReady = false;
bool noteSounding = false;
bool buzzerReady = false;
uint8_t volumeLevel = MAX_VOLUME;
constexpr uint32_t BUZZER_PWM_OWNER = 0x42555A5A;
constexpr uint32_t BUZZER_PWM_CLOCK = 4000000;  // 16 MHz divided by four
uint8_t activeCarol = 0;
size_t noteIndex = 0;
uint32_t noteStarted = 0;
uint32_t lastFrame = 0;
uint32_t lastHeartbeat = 0;
bool heartbeatOn = false;
bool rawButton[CAROL_COUNT] = {HIGH, HIGH, HIGH, HIGH};
bool stableButton[CAROL_COUNT] = {HIGH, HIGH, HIGH, HIGH};
uint32_t changedAt[CAROL_COUNT] = {};

const Carol &carol() { return carols[activeCarol]; }
const Note &currentNote() { return carol().notes[noteIndex]; }

void updateBuzzer() {
  if (!buzzerReady) return;
  if (!noteSounding || volumeLevel == 0) {
    HwPWM2.stop();
    digitalWrite(BUZZER, LOW);
    return;
  }

  // Transpose each melody as a unit toward the KY-006's 1.5–2.5 kHz band.
  // The first three songs start lower than Nyan Cat, so use different ratios.
  const uint16_t frequency = currentNote().hz * 3;
  const uint16_t buzzerHz = activeCarol == NYAN_BUTTON ? (frequency + 1) / 2 : frequency;
  const uint16_t period = BUZZER_PWM_CLOCK / buzzerHz;
  // At 100%, a 50% duty cycle gives the strongest fundamental at GPIO voltage.
  const uint16_t pulse = uint32_t(period) * volumeLevel / (2 * MAX_VOLUME);
  HwPWM2.stop();
  HwPWM2.setMaxValue(period);
  HwPWM2.writePin(BUZZER, pulse);
}

void startNote(uint32_t now) {
  noteStarted = now;
  noteSounding = currentNote().hz != 0;
  updateBuzzer();
}

void stopSong() {
  playing = false;
  noteSounding = false;
  updateBuzzer();
  noteIndex = 0;
}

void startSong(uint8_t selected, uint32_t now) {
  activeCarol = selected;
  noteIndex = 0;
  playing = true;
  startNote(now);
}

void updateButton(uint32_t now) {
  for (uint8_t i = 0; i < CAROL_COUNT; ++i) {
    bool current = digitalRead(BUTTONS[i]);
    if (current != rawButton[i]) {
      rawButton[i] = current;
      changedAt[i] = now;
    }
    if (current != stableButton[i] && now - changedAt[i] >= 35) {
      stableButton[i] = current;
      if (current == LOW) {
        Serial.print("B"); Serial.print(i); Serial.println(" pressed");
        if (playing && activeCarol == i) stopSong(); else startSong(i, now);
      }
    }
  }
}

void updateSong(uint32_t now) {
  if (!playing) return;
  const Note &note = currentNote();
  uint32_t elapsed = now - noteStarted;
  uint16_t gap = activeCarol == NYAN_BUTTON ? 8 : (note.ms > 180 ? 35 : 20);
  if (noteSounding && elapsed >= note.ms - gap) {
    noteSounding = false;
    updateBuzzer();
  }
  if (elapsed < note.ms) return;
  if (++noteIndex == carol().count) {
    if (activeCarol != NYAN_BUTTON) {
      stopSong();
      return;
    }
    noteIndex = 0;
  }
  startNote(now);
}

void drawSnow(uint32_t now) {
  for (uint8_t i = 0; i < 9; ++i) {
    uint8_t x = (i * 31 + 7) % 128;
    uint8_t y = (i * 19 + now / (140 + i * 24)) % 64;
    oled.drawPixel(x, y);
    if (i % 3 == 0 && y > 1 && y < 61) {
      oled.drawPixel(x - 1, y);
      oled.drawPixel(x + 1, y);
    }
  }
}

void drawTree(uint8_t x, uint8_t y) {
  oled.drawTriangle(x, y, x - 7, y + 12, x + 7, y + 12);
  oled.drawTriangle(x, y + 7, x - 10, y + 23, x + 10, y + 23);
  oled.drawBox(x - 2, y + 23, 5, 4);
  oled.drawPixel(x, y - 2);
}

void drawScreen(uint32_t now) {
  oled.clearBuffer();
  if (!playing) {
    drawSnow(now);
    drawSantaCat(oled, now);
  } else {
    drawSnow(now);
    oled.drawFrame(0, 0, 128, 64);
    oled.setFont(u8g2_font_5x7_tr);
    oled.drawStr(20, 9, "* MERRY CHRISTMAS *");
    oled.drawHLine(7, 12, 114);
    oled.setFont(u8g2_font_5x7_tr);
    oled.drawStr(27, 21, carol().title);
    const char *line = carol().lyrics[currentNote().line];
    oled.setFont(u8g2_font_gulim12_t_korean2);
    int width = oled.getUTF8Width(line);
    oled.drawUTF8(max(2, (128 - width) / 2), 35, line);

    // Karaoke progress sweeps under each lyric phrase.
    size_t first = noteIndex;
    while (first > 0 && carol().notes[first - 1].line == currentNote().line) --first;
    size_t last = noteIndex;
    while (last + 1 < carol().count && carol().notes[last + 1].line == currentNote().line) ++last;
    uint32_t total = 0, done = 0;
    for (size_t i = first; i <= last; ++i) {
      total += carol().notes[i].ms;
      if (i < noteIndex) done += carol().notes[i].ms;
    }
    done += min((uint32_t)currentNote().ms, now - noteStarted);
    oled.drawFrame(12, 40, 104, 5);
    oled.drawBox(14, 42, 100 * done / total, 1);

    // Bars pulse at each note and shift slightly between animation frames.
    for (uint8_t i = 0; i < 16; ++i) {
      uint8_t height = 3 + ((i * 7 + noteIndex * 11 + now / 90) % 11);
      oled.drawBox(7 + i * 7, 60 - height, 4, height);
    }
    oled.drawPixel(4, 20 + (now / 170) % 12);
    oled.drawPixel(123, 20 + (now / 210) % 12);
  }
  oled.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED1, OUTPUT);
  for (uint8_t i = 0; i < CAROL_COUNT; ++i) pinMode(BUTTONS[i], INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
  buzzerReady = HwPWM2.takeOwnership(BUZZER_PWM_OWNER) && HwPWM2.addPin(BUZZER);
  if (buzzerReady) HwPWM2.setClockDiv(PWM_PRESCALER_PRESCALER_DIV_4);
  oled.setI2CAddress(0x3C << 1);
  oled.begin();
  Serial.println("Christmas karaoke ready: B0-B3 = P0.11/P0.12/P0.24/P0.25");
  bleReady = beginKaraokeBle();
  Serial.println(bleReady ? "BLE remote ready: Santa Cat" : "BLE initialization failed");
  drawScreen(millis());
}

void loop() {
  uint32_t now = millis();
  if (now - lastHeartbeat >= 500) {
    lastHeartbeat = now;
    heartbeatOn = !heartbeatOn;
    if (heartbeatOn) ledOn(PIN_LED1); else ledOff(PIN_LED1);
    if ((now / 500) % 4 == 0) Serial.println("karaoke alive");
  }
  updateButton(now);
  updateSong(now);
  if (bleReady) {
    const uint8_t level = takeVolumeCommand();
    if (level <= MAX_VOLUME && level != volumeLevel) {
      volumeLevel = level;
      updateBuzzer();
    }
    const uint8_t command = takeSongCommand();
    if (command == 0 && playing) {
      stopSong();
    } else if (command > 0 && command <= CAROL_COUNT) {
      startSong(command - 1, now);
    }
    static uint8_t previousState = 0;
    const uint8_t state = playing ? activeCarol + 1 : 0;
    if (state != previousState) {
      publishSongState(state);
      previousState = state;
    }
  }
  if (now - lastFrame >= 75) {
    lastFrame = now;
    drawScreen(now);
  }
}
