#include "MqttManager.h"

MqttManager::MqttManager(NetworkManager &network)
    : _network(network),
      _mqttClient(_wifiClient),
      _lastReconnectAttempt(0),
      _wasConnected(false)
{
}

void MqttManager::setup()
{
    _mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
    _mqttClient.setCallback([this](char *topic, byte *payload, unsigned int length)
    {
        this->_onMessage(topic, payload, length);
    });
}

void MqttManager::loop()
{
    if (!_network.isConnected())
    {
        if (_wasConnected)
        {
            _wasConnected = false;
            if (statusCallback)
            {
                statusCallback(false);
            }
        }
        return;
    }

    if (_mqttClient.connected())
    {
        _mqttClient.loop();
        return;
    }

    if (_wasConnected)
    {
        _wasConnected = false;
        Serial.println("[MQTT] Disconnected");
        if (statusCallback)
        {
            statusCallback(false);
        }
    }

    unsigned long now = millis();
    if (now - _lastReconnectAttempt >= MQTT_RECONNECT_INTERVAL_MS)
    {
        _lastReconnectAttempt = now;
        _reconnect();
    }
}

void MqttManager::_reconnect()
{
    Serial.print("[MQTT] Connecting to ");
    Serial.println(MQTT_BROKER);

    bool connected = false;
    if (strlen(MQTT_USERNAME) > 0)
    {
        connected = _mqttClient.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD);
    }
    else
    {
        connected = _mqttClient.connect(MQTT_CLIENT_ID);
    }

    if (connected)
    {
        _wasConnected = true;
        Serial.println("[MQTT] Connected");
        _mqttClient.subscribe(MQTT_TOPIC_LAMP_POWER_SET);
        _mqttClient.subscribe(MQTT_TOPIC_LAMP_BRIGHTNESS_SET);
        _mqttClient.subscribe(MQTT_TOPIC_LCD_BACKLIGHT_SET);
        _mqttClient.subscribe(MQTT_TOPIC_SLEEP_TIMER_SET);
        if (statusCallback)
        {
            statusCallback(true);
        }
    }
    else
    {
        Serial.print("[MQTT] Failed, rc=");
        Serial.println(_mqttClient.state());
    }
}

bool MqttManager::_parseBoolPayload(const String &msg, bool &outValue) const
{
    String lower = msg;
    lower.toLowerCase();
    if (lower == "true" || lower == "1" || lower == "on")
    {
        outValue = true;
        return true;
    }
    if (lower == "false" || lower == "0" || lower == "off")
    {
        outValue = false;
        return true;
    }
    return false;
}

bool MqttManager::_parseIntPayload(const String &msg, long &outValue) const
{
    char *endPtr = nullptr;
    long val = strtol(msg.c_str(), &endPtr, 10);
    if (endPtr != msg.c_str() && *endPtr == '\0')
    {
        outValue = val;
        return true;
    }
    return false;
}

void MqttManager::_onMessage(char *topic, byte *payload, unsigned int length)
{
    String msg;
    msg.reserve(length + 1);
    for (unsigned int i = 0; i < length; i++)
    {
        msg += static_cast<char>(payload[i]);
    }
    msg.trim();

    Serial.print("[MQTT] Message [");
    Serial.print(topic);
    Serial.print("]: ");
    Serial.println(msg);

    String topicStr(topic);

    if (topicStr == MQTT_TOPIC_LAMP_POWER_SET)
    {
        bool power = false;
        if (_parseBoolPayload(msg, power) && lampPowerCallback)
        {
            lampPowerCallback(power);
        }
        return;
    }

    if (topicStr == MQTT_TOPIC_LAMP_BRIGHTNESS_SET)
    {
        long val = 0;
        if (_parseIntPayload(msg, val))
        {
            if (val < 1)
            {
                val = 1;
            }
            else if (val > 100)
            {
                val = 100;
            }
            if (lampBrightnessCallback)
            {
                lampBrightnessCallback(static_cast<uint8_t>(val));
            }
        }
        return;
    }

    if (topicStr == MQTT_TOPIC_LCD_BACKLIGHT_SET)
    {
        bool on = false;
        if (_parseBoolPayload(msg, on) && lcdBacklightCallback)
        {
            lcdBacklightCallback(on);
        }
        return;
    }

    if (topicStr == MQTT_TOPIC_SLEEP_TIMER_SET)
    {
        long minutes = 0;
        if (_parseIntPayload(msg, minutes))
        {
            if (minutes < 0)
            {
                minutes = 0;
            }
            else if (minutes > 120)
            {
                minutes = 120;
            }
            if (sleepTimerCallback)
            {
                sleepTimerCallback(static_cast<uint16_t>(minutes));
            }
        }
    }
}

bool MqttManager::isConnected()
{
    return _network.isConnected() && _mqttClient.connected();
}

void MqttManager::publishTemperature(float temperature)
{
    if (!isConnected())
    {
        return;
    }
    char buf[10];
    dtostrf(temperature, 1, 1, buf);
    _mqttClient.publish(MQTT_TOPIC_TEMP, buf, true);
}

void MqttManager::publishHumidity(float humidity)
{
    if (!isConnected())
    {
        return;
    }
    char buf[10];
    dtostrf(humidity, 1, 1, buf);
    _mqttClient.publish(MQTT_TOPIC_HUMIDITY, buf, true);
}

void MqttManager::publishLampPower(bool power)
{
    if (!isConnected())
    {
        return;
    }
    _mqttClient.publish(MQTT_TOPIC_LAMP_POWER_STATE, power ? "true" : "false", true);
}

void MqttManager::publishLampBrightness(uint8_t brightness)
{
    if (!isConnected())
    {
        return;
    }
    char buf[6];
    snprintf(buf, sizeof(buf), "%u", brightness);
    _mqttClient.publish(MQTT_TOPIC_LAMP_BRIGHTNESS_STATE, buf, true);
}

void MqttManager::publishLcdBacklight(bool on)
{
    if (!isConnected())
    {
        return;
    }
    _mqttClient.publish(MQTT_TOPIC_LCD_BACKLIGHT_STATE, on ? "true" : "false", true);
}

void MqttManager::publishSleepTimer(uint16_t minutes)
{
    if (!isConnected())
    {
        return;
    }
    char buf[8];
    snprintf(buf, sizeof(buf), "%u", minutes);
    _mqttClient.publish(MQTT_TOPIC_SLEEP_TIMER_STATE, buf, true);
}
