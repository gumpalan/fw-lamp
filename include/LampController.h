#pragma once
#include <Arduino.h>
#include <functional>
#include "Config.h"

class LampController
{
private:
    byte _pin;
    uint8_t _pwmChannel;
    bool _isOn = false;
    uint8_t _brightness = LAMP_DEFAULT_BRIGHTNESS;
    uint8_t _currentDuty = 0;
    uint8_t _targetDuty = 0;
    unsigned long _lastFadeUpdate = 0;
    unsigned long _timerEndMs = 0;
    uint16_t _timerMinutes = 0;

    void _updateTargetDuty();
    void _fadeHandle();
    void _timerHandle();

public:
    std::function<void(bool)> powerChangedCallback;
    std::function<void(uint8_t)> brightnessChangedCallback;
    std::function<void(uint16_t)> timerChangedCallback;

    LampController(byte pin, uint8_t pwmChannel);
    void setup();
    void loop();
    void setPower(bool on);
    void togglePower();
    void setBrightness(uint8_t percent);
    void adjustBrightness(int8_t delta);
    void setSleepTimer(uint16_t minutes);
    void cycleSleepTimer();
    bool isOn() const;
    uint8_t getBrightness() const;
    uint16_t getTimerMinutes() const;
    uint16_t getTimerRemainingMinutes() const;
};
