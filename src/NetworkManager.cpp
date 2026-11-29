#include "NetworkManager.h"

NetworkManager::NetworkManager()
    : _state(WifiState::DISCONNECTED),
      _lastReconnectAttempt(0),
      _lastNtpSync(0),
      _ntpSynced(false),
      _lastNtpTimeStr("--:--")
{
}

void NetworkManager::setup()
{
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    _startConnect();
}

void NetworkManager::loop()
{
    unsigned long now = millis();
    wl_status_t wifiStatus = WiFi.status();

    switch (_state)
    {
    case WifiState::DISCONNECTED:
        if (now - _lastReconnectAttempt >= WIFI_RECONNECT_INTERVAL_MS)
        {
            _startConnect();
        }
        break;

    case WifiState::CONNECTING:
        if (wifiStatus == WL_CONNECTED)
        {
            _state = WifiState::CONNECTED;
            Serial.print("[WiFi] Connected, IP: ");
            Serial.println(WiFi.localIP());
            _syncNtp();
            if (statusCallback)
            {
                statusCallback(true);
            }
        }
        else if (now - _lastReconnectAttempt >= WIFI_RECONNECT_INTERVAL_MS)
        {
            _state = WifiState::DISCONNECTED;
            WiFi.disconnect();
            Serial.println("[WiFi] Connection timeout, retrying...");
        }
        break;

    case WifiState::CONNECTED:
        if (wifiStatus != WL_CONNECTED)
        {
            _state = WifiState::DISCONNECTED;
            _lastReconnectAttempt = now;
            Serial.println("[WiFi] Disconnected");
            if (statusCallback)
            {
                statusCallback(false);
            }
            break;
        }

        _updateNtpStatus();

        if (now - _lastNtpSync >= NTP_SYNC_INTERVAL_MS)
        {
            _syncNtp();
        }
        break;
    }
}

void NetworkManager::_startConnect()
{
    _lastReconnectAttempt = millis();
    _state = WifiState::CONNECTING;
    Serial.print("[WiFi] Connecting to ");
    Serial.println(WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void NetworkManager::_syncNtp()
{
    _lastNtpSync = millis();
    configTime(NTP_GMT_OFFSET_SEC, NTP_DAYLIGHT_OFFSET_SEC, NTP_SERVER);
    Serial.println("[NTP] Sync initiated");
}

void NetworkManager::_updateNtpStatus()
{
    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 0))
    {
        if (!_ntpSynced)
        {
            _ntpSynced = true;
            char buf[6];
            snprintf(buf, sizeof(buf), "%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
            _lastNtpTimeStr = String(buf);
            Serial.print("[NTP] Time synced: ");
            Serial.println(getFormattedTime());
        }
    }
}

bool NetworkManager::isConnected() const
{
    return _state == WifiState::CONNECTED && WiFi.status() == WL_CONNECTED;
}

bool NetworkManager::isNtpSynced() const
{
    return _ntpSynced;
}

String NetworkManager::getFormattedTime() const
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 0))
    {
        return "--:--:--";
    }
    char buf[9];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
    return String(buf);
}

String NetworkManager::getLastNtpSyncString() const
{
    return _lastNtpTimeStr;
}

String NetworkManager::getIpString() const
{
    if (!isConnected())
    {
        return "0.0.0.0";
    }
    return WiFi.localIP().toString();
}

int NetworkManager::getRssi() const
{
    if (!isConnected())
    {
        return 0;
    }
    return WiFi.RSSI();
}
