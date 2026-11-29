#include <Arduino.h>
#include "Config.h"
#include "DeviceIoT.h"

DeviceIoT deviceIoT;

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);
    deviceIoT.setup();
}

void loop()
{
    deviceIoT.loop();
}
