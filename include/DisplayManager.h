#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "Config.h"

enum class DisplayPage
{
    MAIN,
    NETWORK,
    TIMER
};

class DisplayManager
{
private:
    LiquidCrystal_I2C _lcd;
    DisplayPage _page = DisplayPage::MAIN;
    bool _backlightOn = true;
    unsigned long _lastRefresh = 0;

    String _timeStr = "--:--:--";
    float _temperature = NAN;
    float _humidity = NAN;
    bool _lampOn = false;
    uint8_t _brightness = 0;
    uint16_t _timerRemainingMin = 0;

    bool _wifiConnected = false;
    bool _mqttConnected = false;
    String _ipStr = "0.0.0.0";
    String _lastNtpStr = "--:--";

    void _render();
    void _renderMain();
    void _renderNetwork();
    void _renderTimer();
    void _printPaddedLine(uint8_t row, const String &text);

public:
    std::function<void(bool)> backlightChangedCallback;

    DisplayManager(uint8_t addr, uint8_t cols, uint8_t rows);
    void setup();
    void loop();
    void nextPage();
    DisplayPage getPage() const;
    void setBacklight(bool on);
    void toggleBacklight();
    bool isBacklightOn() const;
    void setTime(const String &timeStr);
    void setSensorData(float temperature, float humidity);
    void setLampState(bool isOn, uint8_t brightness);
    void setTimerRemaining(uint16_t minutes);
    void setNetworkInfo(bool wifiOk, bool mqttOk, const String &ip, const String &lastNtp);
};
