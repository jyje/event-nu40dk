#pragma once

#include <Arduino.h>

namespace board {
constexpr uint8_t kOledAddress = 0x3C;
// Enable only after confirming a passive piezo or compatible driver and pin.
constexpr int kPiezoPin = -1;
constexpr uint8_t kButtons[] = {
    PIN_BUTTON1, PIN_BUTTON2, PIN_BUTTON3, PIN_BUTTON4,
};
}
