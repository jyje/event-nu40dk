#pragma once

#include <stdint.h>

enum class ClockAction : uint8_t {
  SelectSetting,
  AdvanceHour,
  AdvanceMinute,
  ToggleAlarm,
  DismissAlarm,
};

class Clock {
 public:
  static constexpr uint32_t kRingDurationMs = 30000;

  void begin(uint32_t now) { lastTick_ = now; }

  void tick(uint32_t now) {
    if (ringing_ && now - ringStarted_ >= kRingDurationMs) {
      ringing_ = false;
    }

    const uint32_t elapsed = now - lastTick_;
    const uint32_t seconds = elapsed / 1000;
    lastTick_ += seconds * 1000;
    const uint32_t target = alarmMinute_ * 60UL;
    const uint32_t distance = (target + kDaySeconds - timeSeconds_) % kDaySeconds;
    if (timeSet_ && alarmEnabled_ && seconds >= (distance ? distance : kDaySeconds)) {
      ringing_ = true;
      ringStarted_ = now;
    }
    timeSeconds_ = (timeSeconds_ + seconds) % kDaySeconds;
  }

  void handle(ClockAction action, uint32_t now) {
    switch (action) {
      case ClockAction::SelectSetting:
        settingAlarm_ = !settingAlarm_;
        break;
      case ClockAction::AdvanceHour:
        adjust(60, now);
        break;
      case ClockAction::AdvanceMinute:
        adjust(1, now);
        break;
      case ClockAction::ToggleAlarm:
        alarmEnabled_ = !alarmEnabled_;
        if (!alarmEnabled_) {
          ringing_ = false;
        }
        break;
      case ClockAction::DismissAlarm:
        ringing_ = false;
        break;
    }
  }

  uint16_t minuteOfDay() const { return timeSeconds_ / 60; }
  uint16_t alarmMinute() const { return alarmMinute_; }
  bool timeSet() const { return timeSet_; }
  bool alarmEnabled() const { return alarmEnabled_; }
  bool settingAlarm() const { return settingAlarm_; }
  bool ringing() const { return ringing_; }

 private:
  static constexpr uint16_t kDayMinutes = 24 * 60;
  static constexpr uint32_t kDaySeconds = kDayMinutes * 60UL;

  void adjust(uint16_t minutes, uint32_t now) {
    if (settingAlarm_) {
      alarmMinute_ = increment(alarmMinute_, minutes);
    } else {
      timeSeconds_ = increment(timeSet_ ? minuteOfDay() : 0, minutes) * 60UL;
      lastTick_ = now;
      timeSet_ = true;
    }
  }

  static uint16_t increment(uint16_t minuteOfDay, uint16_t step) {
    // Editing minutes wraps within the selected hour.
    if (step == 1) {
      return minuteOfDay / 60 * 60 + (minuteOfDay % 60 + 1) % 60;
    }
    return (minuteOfDay + step) % kDayMinutes;
  }

  uint32_t lastTick_ = 0;
  uint32_t timeSeconds_ = 0;
  uint32_t ringStarted_ = 0;
  uint16_t alarmMinute_ = 7 * 60;
  bool timeSet_ = false;
  bool alarmEnabled_ = false;
  bool settingAlarm_ = false;
  bool ringing_ = false;
};
