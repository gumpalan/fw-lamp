#pragma once
#include <Arduino.h>
#include <DHT.h>
#include <functional>
#include "Config.h"

class SensorDHT
{
private:
    byte _pin;
    uint8_t _type;
    DHT _dht;
    unsigned long _lastRead = 0;
    float _temperature = NAN;
    float _humidity = NAN;

    void _readSensor();

public:
    std::function<void(float, float)> readingCallback;

    SensorDHT(byte pin, uint8_t type);
    void setup();
    void loop();
    float getTemperature() const;
    float getHumidity() const;
    bool hasValidReading() const;
};
