#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <functional>
#include "Config.h"
#include "NetworkManager.h"

class MqttManager
{
private:
    NetworkManager &_network;
    WiFiClient _wifiClient;
    PubSubClient _mqttClient;
    unsigned long _lastReconnectAttempt = 0;
    bool _wasConnected = false;

    void _reconnect();
    void _onMessage(char *topic, byte *payload, unsigned int length);
    bool _parseBoolPayload(const String &msg, bool &outValue) const;
    bool _parseIntPayload(const String &msg, long &outValue) const;

public:
    std::function<void(bool)> statusCallback;
    std::function<void(bool)> lampPowerCallback;
    std::function<void(uint8_t)> lampBrightnessCallback;
    std::function<void(bool)> lcdBacklightCallback;
    std::function<void(uint16_t)> sleepTimerCallback;

    MqttManager(NetworkManager &network);
    void setup();
    void loop();
    bool isConnected();
    void publishTemperature(float temperature);
    void publishHumidity(float humidity);
    void publishLampPower(bool power);
    void publishLampBrightness(uint8_t brightness);
    void publishLcdBacklight(bool on);
    void publishSleepTimer(uint16_t minutes);
};
