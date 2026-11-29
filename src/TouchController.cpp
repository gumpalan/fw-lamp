#include "TouchController.h"

TouchController::TouchController(byte pin1, byte pin2, byte pin3, bool activeHigh)
    : _activeHigh(activeHigh)
{
    byte pins[BUTTON_COUNT] = {pin1, pin2, pin3};
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        _buttons[i] = {pins[i], false, false, 0, 0, 0, false};
    }
}

void TouchController::setup()
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        pinMode(_buttons[i].pin, INPUT);
    }
}

void TouchController::loop()
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        _processButton(i);
    }
}

bool TouchController::_readPin(byte pin) const
{
    bool raw = digitalRead(pin) == HIGH;
    return _activeHigh ? raw : !raw;
}

void TouchController::_processButton(uint8_t index)
{
    TouchButtonState &btn = _buttons[index];
    unsigned long now = millis();
    bool reading = _readPin(btn.pin);

    if (reading != btn.lastReading)
    {
        btn.lastDebounceTime = now;
        btn.lastReading = reading;
    }

    if ((now - btn.lastDebounceTime) >= TOUCH_DEBOUNCE_MS)
    {
        if (reading != btn.stableState)
        {
            btn.stableState = reading;

            if (btn.stableState)
            {
                btn.pressStartTime = now;
                btn.lastRepeatTime = now;
                btn.longPressTriggered = false;
            }
            else
            {
                if (!btn.longPressTriggered && tapCallback)
                {
                    tapCallback(index);
                }
            }
        }
        else if (btn.stableState)
        {
            if (!btn.longPressTriggered && (now - btn.pressStartTime >= TOUCH_LONG_PRESS_MS))
            {
                btn.longPressTriggered = true;
                btn.lastRepeatTime = now;
                if (longPressCallback)
                {
                    longPressCallback(index);
                }
            }
            else if (btn.longPressTriggered && (now - btn.lastRepeatTime >= TOUCH_REPEAT_INTERVAL_MS))
            {
                btn.lastRepeatTime = now;
                if (repeatHoldCallback)
                {
                    repeatHoldCallback(index);
                }
            }
        }
    }
}
