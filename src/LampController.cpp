#include "LampController.h"

LampController::LampController(byte pin, uint8_t pwmChannel)
    : _pin(pin),
      _pwmChannel(pwmChannel),
      _isOn(false),
      _brightness(LAMP_DEFAULT_BRIGHTNESS),
      _currentDuty(0),
      _targetDuty(0),
      _lastFadeUpdate(0),
      _timerEndMs(0),
      _timerMinutes(0)
{
}

void LampController::setup()
{
    ledcSetup(_pwmChannel, LAMP_PWM_FREQ, LAMP_PWM_RESOLUTION);
    ledcAttachPin(_pin, _pwmChannel);
    ledcWrite(_pwmChannel, 0);
}

void LampController::loop()
{
    _fadeHandle();
    _timerHandle();
}

void LampController::_updateTargetDuty()
{
    if (!_isOn)
    {
        _targetDuty = 0;
        return;
    }
    _targetDuty = map(_brightness, 1, 100, 3, 255);
}

void LampController::_fadeHandle()
{
    if (_currentDuty == _targetDuty)
    {
        return;
    }

    unsigned long now = millis();
    if (now - _lastFadeUpdate >= LAMP_FADE_INTERVAL_MS)
    {
        _lastFadeUpdate = now;
        if (_currentDuty < _targetDuty)
        {
            _currentDuty++;
        }
        else
        {
            _currentDuty--;
        }
        ledcWrite(_pwmChannel, _currentDuty);
    }
}

void LampController::_timerHandle()
{
    if (_timerMinutes == 0 || !_isOn)
    {
        return;
    }

    if (static_cast<long>(millis() - _timerEndMs) >= 0)
    {
        _timerMinutes = 0;
        _timerEndMs = 0;
        setPower(false);
        if (timerChangedCallback)
        {
            timerChangedCallback(0);
        }
    }
}

void LampController::setPower(bool on)
{
    if (_isOn == on)
    {
        return;
    }
    _isOn = on;
    if (!_isOn)
    {
        _timerMinutes = 0;
        _timerEndMs = 0;
    }
    _updateTargetDuty();
    if (powerChangedCallback)
    {
        powerChangedCallback(_isOn);
    }
}

void LampController::togglePower()
{
    setPower(!_isOn);
}

void LampController::setBrightness(uint8_t percent)
{
    uint8_t clamped = percent;
    if (clamped < 1)
    {
        clamped = 1;
    }
    else if (clamped > 100)
    {
        clamped = 100;
    }

    bool changed = (_brightness != clamped);
    _brightness = clamped;

    if (!_isOn)
    {
        _isOn = true;
        if (powerChangedCallback)
        {
            powerChangedCallback(true);
        }
    }

    _updateTargetDuty();
    if (changed && brightnessChangedCallback)
    {
        brightnessChangedCallback(_brightness);
    }
}

void LampController::adjustBrightness(int8_t delta)
{
    int16_t next = static_cast<int16_t>(_brightness) + delta;
    if (next < 1)
    {
        next = 1;
    }
    else if (next > 100)
    {
        next = 100;
    }
    setBrightness(static_cast<uint8_t>(next));
}

void LampController::setSleepTimer(uint16_t minutes)
{
    _timerMinutes = minutes;
    if (minutes > 0)
    {
        _timerEndMs = millis() + (static_cast<unsigned long>(minutes) * 60000UL);
        if (!_isOn)
        {
            setPower(true);
        }
    }
    else
    {
        _timerEndMs = 0;
    }
    if (timerChangedCallback)
    {
        timerChangedCallback(_timerMinutes);
    }
}

void LampController::cycleSleepTimer()
{
    if (_timerMinutes == 0)
    {
        setSleepTimer(15);
    }
    else if (_timerMinutes == 15)
    {
        setSleepTimer(30);
    }
    else if (_timerMinutes == 30)
    {
        setSleepTimer(60);
    }
    else
    {
        setSleepTimer(0);
    }
}

bool LampController::isOn() const
{
    return _isOn;
}

uint8_t LampController::getBrightness() const
{
    return _brightness;
}

uint16_t LampController::getTimerMinutes() const
{
    return _timerMinutes;
}

uint16_t LampController::getTimerRemainingMinutes() const
{
    if (_timerMinutes == 0 || !_isOn)
    {
        return 0;
    }
    long remainingMs = static_cast<long>(_timerEndMs - millis());
    if (remainingMs <= 0)
    {
        return 0;
    }
    return static_cast<uint16_t>((remainingMs + 59999L) / 60000L);
}
