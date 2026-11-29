#pragma once
#include <Arduino.h>
#include <functional>
#include "Config.h"

struct TouchButtonState
{
    byte pin;
    bool stableState;
    bool lastReading;
    unsigned long lastDebounceTime;
    unsigned long pressStartTime;
    unsigned long lastRepeatTime;
    bool longPressTriggered;
};

class TouchController
{
private:
    static const uint8_t BUTTON_COUNT = 3;
    TouchButtonState _buttons[BUTTON_COUNT];
    bool _activeHigh;

    bool _readPin(byte pin) const;
    void _processButton(uint8_t index);

public:
    std::function<void(uint8_t)> tapCallback;
    std::function<void(uint8_t)> longPressCallback;
    std::function<void(uint8_t)> repeatHoldCallback;

    TouchController(byte pin1, byte pin2, byte pin3, bool activeHigh = TOUCH_ACTIVE_HIGH);
    void setup();
    void loop();
};
