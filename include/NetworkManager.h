#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include <functional>
#include "Config.h"

enum class WifiState
{
    DISCONNECTED,
    CONNECTING,
    CONNECTED
};

class NetworkManager
{
private:
    WifiState _state = WifiState::DISCONNECTED;
    unsigned long _lastReconnectAttempt = 0;
    unsigned long _lastNtpSync = 0;
    bool _ntpSynced = false;
    String _lastNtpTimeStr = "--:--";

    void _startConnect();
    void _syncNtp();
    void _updateNtpStatus();

public:
    std::function<void(bool)> statusCallback;

    NetworkManager();
    void setup();
    void loop();
    bool isConnected() const;
    bool isNtpSynced() const;
    String getFormattedTime() const;
    String getLastNtpSyncString() const;
    String getIpString() const;
    int getRssi() const;
};
