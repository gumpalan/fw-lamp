#include "SensorDHT.h"

SensorDHT::SensorDHT(byte pin, uint8_t type)
    : _pin(pin),
      _type(type),
      _dht(pin, type),
      _lastRead(0),
      _temperature(NAN),
      _humidity(NAN)
{
}

void SensorDHT::setup()
{
    _dht.begin();
}

void SensorDHT::loop()
{
    unsigned long now = millis();
    if (now - _lastRead >= DHT_READ_INTERVAL_MS)
    {
        _lastRead = now;
        _readSensor();
    }
}

void SensorDHT::_readSensor()
{
    float h = _dht.readHumidity();
    float t = _dht.readTemperature();

    if (isnan(h) || isnan(t))
    {
        Serial.println("[DHT] Failed to read sensor");
        return;
    }

    _humidity = h;
    _temperature = t;

    if (readingCallback)
    {
        readingCallback(_temperature, _humidity);
    }
}

float SensorDHT::getTemperature() const
{
    return _temperature;
}

float SensorDHT::getHumidity() const
{
    return _humidity;
}

bool SensorDHT::hasValidReading() const
{
    return !isnan(_temperature) && !isnan(_humidity);
}
