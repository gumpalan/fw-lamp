#include "DisplayManager.h"

DisplayManager::DisplayManager(uint8_t addr, uint8_t cols, uint8_t rows)
    : _lcd(addr, cols, rows),
      _page(DisplayPage::MAIN),
      _backlightOn(true),
      _lastRefresh(0),
      _timeStr("--:--:--"),
      _temperature(NAN),
      _humidity(NAN),
      _lampOn(false),
      _brightness(0),
      _timerRemainingMin(0),
      _wifiConnected(false),
      _mqttConnected(false),
      _ipStr("0.0.0.0"),
      _lastNtpStr("--:--")
{
}

void DisplayManager::setup()
{
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    _lcd.init();
    _lcd.backlight();
    _render();
}

void DisplayManager::loop()
{
    unsigned long now = millis();
    if (now - _lastRefresh >= LCD_REFRESH_INTERVAL_MS)
    {
        _lastRefresh = now;
        _render();
    }
}

void DisplayManager::_render()
{
    switch (_page)
    {
    case DisplayPage::MAIN:
        _renderMain();
        break;
    case DisplayPage::NETWORK:
        _renderNetwork();
        break;
    case DisplayPage::TIMER:
        _renderTimer();
        break;
    }
}

void DisplayManager::_renderMain()
{
    char tempBuf[8];
    if (isnan(_temperature))
    {
        snprintf(tempBuf, sizeof(tempBuf), "--.-C");
    }
    else
    {
        snprintf(tempBuf, sizeof(tempBuf), "%4.1fC", _temperature);
    }

    char line1[17];
    snprintf(line1, sizeof(line1), "%-8s   %5s", _timeStr.c_str(), tempBuf);

    char humBuf[6];
    if (isnan(_humidity))
    {
        snprintf(humBuf, sizeof(humBuf), "--%%");
    }
    else
    {
        snprintf(humBuf, sizeof(humBuf), "%2.0f%%", _humidity);
    }

    char lampBuf[10];
    if (_lampOn)
    {
        snprintf(lampBuf, sizeof(lampBuf), "Lamp:%3u%%", _brightness);
    }
    else
    {
        snprintf(lampBuf, sizeof(lampBuf), "Lamp: OFF");
    }

    char line2[17];
    snprintf(line2, sizeof(line2), "H:%-4s %9s", humBuf, lampBuf);

    _printPaddedLine(0, String(line1));
    _printPaddedLine(1, String(line2));
}

void DisplayManager::_renderNetwork()
{
    char line1[17];
    snprintf(line1, sizeof(line1), "W:%-3s M:%-3s %4s",
             _wifiConnected ? "OK" : "NO",
             _mqttConnected ? "OK" : "NO",
             _lastNtpStr.c_str());

    char line2[17];
    snprintf(line2, sizeof(line2), "IP:%-13s", _ipStr.c_str());

    _printPaddedLine(0, String(line1));
    _printPaddedLine(1, String(line2));
}

void DisplayManager::_renderTimer()
{
    char line1[17];
    snprintf(line1, sizeof(line1), "Sleep Timer");

    char line2[17];
    if (_timerRemainingMin == 0)
    {
        snprintf(line2, sizeof(line2), "Status: OFF");
    }
    else
    {
        snprintf(line2, sizeof(line2), "Left: %3u min", _timerRemainingMin);
    }

    _printPaddedLine(0, String(line1));
    _printPaddedLine(1, String(line2));
}

void DisplayManager::_printPaddedLine(uint8_t row, const String &text)
{
    String out = text.substring(0, LCD_COLS);
    while (out.length() < LCD_COLS)
    {
        out += ' ';
    }
    _lcd.setCursor(0, row);
    _lcd.print(out);
}

void DisplayManager::nextPage()
{
    if (_page == DisplayPage::MAIN)
    {
        _page = DisplayPage::NETWORK;
    }
    else if (_page == DisplayPage::NETWORK)
    {
        _page = DisplayPage::TIMER;
    }
    else
    {
        _page = DisplayPage::MAIN;
    }
    _render();
}

DisplayPage DisplayManager::getPage() const
{
    return _page;
}

void DisplayManager::setBacklight(bool on)
{
    if (_backlightOn == on)
    {
        return;
    }
    _backlightOn = on;
    if (_backlightOn)
    {
        _lcd.backlight();
    }
    else
    {
        _lcd.noBacklight();
    }
    if (backlightChangedCallback)
    {
        backlightChangedCallback(_backlightOn);
    }
}

void DisplayManager::toggleBacklight()
{
    setBacklight(!_backlightOn);
}

bool DisplayManager::isBacklightOn() const
{
    return _backlightOn;
}

void DisplayManager::setTime(const String &timeStr)
{
    _timeStr = timeStr;
}

void DisplayManager::setSensorData(float temperature, float humidity)
{
    _temperature = temperature;
    _humidity = humidity;
}

void DisplayManager::setLampState(bool isOn, uint8_t brightness)
{
    _lampOn = isOn;
    _brightness = brightness;
}

void DisplayManager::setTimerRemaining(uint16_t minutes)
{
    _timerRemainingMin = minutes;
}

void DisplayManager::setNetworkInfo(bool wifiOk, bool mqttOk, const String &ip, const String &lastNtp)
{
    _wifiConnected = wifiOk;
    _mqttConnected = mqttOk;
    _ipStr = ip;
    _lastNtpStr = lastNtp;
}
