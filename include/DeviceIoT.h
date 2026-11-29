#pragma once
#include <Arduino.h>
#include "Config.h"
#include "NetworkManager.h"
#include "MqttManager.h"
#include "SensorDHT.h"
#include "LampController.h"
#include "TouchController.h"
#include "DisplayManager.h"

class DeviceIoT
{
private:
    NetworkManager _networkManager;
    MqttManager _mqttManager;
    SensorDHT _sensorDht;
    LampController _lampController;
    TouchController _touchController;
    DisplayManager _displayManager;
    unsigned long _lastDisplaySync = 0;

    void _onWifiStatus(bool connected);
    void _onMqttStatus(bool connected);
    void _onSensorReading(float temperature, float humidity);
    void _onLampPowerChanged(bool isOn);
    void _onLampBrightnessChanged(uint8_t brightness);
    void _onTouchTap(uint8_t buttonIndex);
    void _onTouchLongPress(uint8_t buttonIndex);
    void _onTouchRepeatHold(uint8_t buttonIndex);
    void _syncDisplay();

public:
    DeviceIoT();
    void setup();
    void loop();
};
