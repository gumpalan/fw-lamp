#include "DeviceIoT.h"

DeviceIoT::DeviceIoT()
    : _networkManager(),
      _mqttManager(_networkManager),
      _sensorDht(DHT_PIN, DHT_TYPE),
      _lampController(LAMP_PWM_PIN, LAMP_PWM_CHANNEL),
      _touchController(TOUCH_1_PIN, TOUCH_2_PIN, TOUCH_3_PIN, TOUCH_ACTIVE_HIGH),
      _displayManager(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS),
      _lastDisplaySync(0)
{
    _networkManager.statusCallback = [this](bool connected)
    {
        this->_onWifiStatus(connected);
    };

    _mqttManager.statusCallback = [this](bool connected)
    {
        this->_onMqttStatus(connected);
    };

    _mqttManager.lampPowerCallback = [this](bool power)
    {
        this->_lampController.setPower(power);
    };

    _mqttManager.lampBrightnessCallback = [this](uint8_t brightness)
    {
        this->_lampController.setBrightness(brightness);
    };

    _mqttManager.lcdBacklightCallback = [this](bool on)
    {
        this->_displayManager.setBacklight(on);
    };

    _mqttManager.sleepTimerCallback = [this](uint16_t minutes)
    {
        this->_lampController.setSleepTimer(minutes);
    };

    _sensorDht.readingCallback = [this](float temperature, float humidity)
    {
        this->_onSensorReading(temperature, humidity);
    };

    _lampController.powerChangedCallback = [this](bool isOn)
    {
        this->_onLampPowerChanged(isOn);
    };

    _lampController.brightnessChangedCallback = [this](uint8_t brightness)
    {
        this->_onLampBrightnessChanged(brightness);
    };

    _lampController.timerChangedCallback = [this](uint16_t minutes)
    {
        this->_mqttManager.publishSleepTimer(minutes);
        this->_displayManager.setTimerRemaining(minutes);
    };

    _displayManager.backlightChangedCallback = [this](bool on)
    {
        this->_mqttManager.publishLcdBacklight(on);
    };

    _touchController.tapCallback = [this](uint8_t buttonIndex)
    {
        this->_onTouchTap(buttonIndex);
    };

    _touchController.longPressCallback = [this](uint8_t buttonIndex)
    {
        this->_onTouchLongPress(buttonIndex);
    };

    _touchController.repeatHoldCallback = [this](uint8_t buttonIndex)
    {
        this->_onTouchRepeatHold(buttonIndex);
    };
}

void DeviceIoT::setup()
{
    pinMode(STATUS_LED_PIN, OUTPUT);
    digitalWrite(STATUS_LED_PIN, LOW);

    _displayManager.setup();
    _lampController.setup();
    _touchController.setup();
    _sensorDht.setup();
    _networkManager.setup();
    _mqttManager.setup();
}

void DeviceIoT::loop()
{
    _networkManager.loop();
    _mqttManager.loop();
    _sensorDht.loop();
    _lampController.loop();
    _touchController.loop();
    _syncDisplay();
    _displayManager.loop();
}

void DeviceIoT::_onWifiStatus(bool connected)
{
    digitalWrite(STATUS_LED_PIN, connected ? HIGH : LOW);
}

void DeviceIoT::_onMqttStatus(bool connected)
{
    if (!connected)
    {
        return;
    }

    // Republish full device state on (re)connect so the broker stays in sync.
    _mqttManager.publishLampPower(_lampController.isOn());
    _mqttManager.publishLampBrightness(_lampController.getBrightness());
    _mqttManager.publishLcdBacklight(_displayManager.isBacklightOn());
    _mqttManager.publishSleepTimer(_lampController.getTimerRemainingMinutes());

    if (_sensorDht.hasValidReading())
    {
        _mqttManager.publishTemperature(_sensorDht.getTemperature());
        _mqttManager.publishHumidity(_sensorDht.getHumidity());
    }
}

void DeviceIoT::_onSensorReading(float temperature, float humidity)
{
    _displayManager.setSensorData(temperature, humidity);
    _mqttManager.publishTemperature(temperature);
    _mqttManager.publishHumidity(humidity);
}

void DeviceIoT::_onLampPowerChanged(bool isOn)
{
    _displayManager.setLampState(isOn, _lampController.getBrightness());
    _mqttManager.publishLampPower(isOn);
}

void DeviceIoT::_onLampBrightnessChanged(uint8_t brightness)
{
    _displayManager.setLampState(_lampController.isOn(), brightness);
    _mqttManager.publishLampBrightness(brightness);
}

void DeviceIoT::_onTouchTap(uint8_t buttonIndex)
{
    switch (buttonIndex)
    {
    case 0:
        _lampController.togglePower();
        break;
    case 1:
        if (_displayManager.getPage() == DisplayPage::TIMER)
        {
            _lampController.cycleSleepTimer();
        }
        else
        {
            _lampController.adjustBrightness(LAMP_BRIGHTNESS_STEP);
        }
        break;
    case 2:
        _lampController.adjustBrightness(-LAMP_BRIGHTNESS_STEP);
        break;
    default:
        break;
    }
}

void DeviceIoT::_onTouchLongPress(uint8_t buttonIndex)
{
    switch (buttonIndex)
    {
    case 0:
        _displayManager.toggleBacklight();
        break;
    case 2:
        _displayManager.nextPage();
        break;
    default:
        break;
    }
}

void DeviceIoT::_onTouchRepeatHold(uint8_t buttonIndex)
{
    if (_displayManager.getPage() == DisplayPage::TIMER)
    {
        return;
    }

    switch (buttonIndex)
    {
    case 1:
        _lampController.adjustBrightness(LAMP_BRIGHTNESS_STEP);
        break;
    case 2:
        _lampController.adjustBrightness(-LAMP_BRIGHTNESS_STEP);
        break;
    default:
        break;
    }
}

void DeviceIoT::_syncDisplay()
{
    unsigned long now = millis();
    if (now - _lastDisplaySync >= LCD_REFRESH_INTERVAL_MS)
    {
        _lastDisplaySync = now;
        _displayManager.setTime(_networkManager.getFormattedTime());
        _displayManager.setLampState(_lampController.isOn(), _lampController.getBrightness());
        _displayManager.setTimerRemaining(_lampController.getTimerRemainingMinutes());
        _displayManager.setNetworkInfo(
            _networkManager.isConnected(),
            _mqttManager.isConnected(),
            _networkManager.getIpString(),
            _networkManager.getLastNtpSyncString());
    }
}
