#pragma once

// ── Serial ────────────────────────────────────────────────────────────────────
#define SERIAL_BAUD_RATE 115200

// ── WiFi ──────────────────────────────────────────────────────────────────────
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define WIFI_RECONNECT_INTERVAL_MS 10000

// ── NTP ───────────────────────────────────────────────────────────────────────
#define NTP_SERVER "pool.ntp.org"
#define NTP_GMT_OFFSET_SEC 25200        // UTC+7 (WIB)
#define NTP_DAYLIGHT_OFFSET_SEC 0
#define NTP_SYNC_INTERVAL_MS 86400000UL // 24 h

// ── MQTT ──────────────────────────────────────────────────────────────────────
#define MQTT_BROKER "192.168.1.100"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "room-lamp-1"
#define MQTT_USERNAME ""
#define MQTT_PASSWORD ""
#define MQTT_RECONNECT_INTERVAL_MS 5000

// MQTT topics — mapped to devices.yaml entry "room-lamp"
#define MQTT_TOPIC_TEMP                  "gumpalan/room-lamp-1/sensor/temperature"
#define MQTT_TOPIC_HUMIDITY              "gumpalan/room-lamp-1/sensor/humidity"
#define MQTT_TOPIC_LAMP_POWER_SET        "gumpalan/room-lamp-1/lamp/power/set"
#define MQTT_TOPIC_LAMP_POWER_STATE      "gumpalan/room-lamp-1/lamp/power/state"
#define MQTT_TOPIC_LAMP_BRIGHTNESS_SET   "gumpalan/room-lamp-1/lamp/brightness/set"
#define MQTT_TOPIC_LAMP_BRIGHTNESS_STATE "gumpalan/room-lamp-1/lamp/brightness/state"
#define MQTT_TOPIC_LCD_BACKLIGHT_SET     "gumpalan/room-lamp-1/lcd/backlight/set"
#define MQTT_TOPIC_LCD_BACKLIGHT_STATE   "gumpalan/room-lamp-1/lcd/backlight/state"
#define MQTT_TOPIC_SLEEP_TIMER_SET       "gumpalan/room-lamp-1/lamp/timer/set"
#define MQTT_TOPIC_SLEEP_TIMER_STATE     "gumpalan/room-lamp-1/lamp/timer/state"

// ── Pin mapping (ESP32 DevKit V1, 30-pin) ─────────────────────────────────────
#define STATUS_LED_PIN 2    // Onboard LED — HIGH = WiFi connected
#define I2C_SDA_PIN    21
#define I2C_SCL_PIN    22
#define LAMP_PWM_PIN   25   // XY-MOS gate
#define DHT_PIN        27
#define TOUCH_1_PIN    32   // Tap: lamp toggle | Long: LCD backlight toggle
#define TOUCH_2_PIN    33   // Tap/Hold: brightness +  | Timer page: cycle timer
#define TOUCH_3_PIN    26   // Tap/Hold: brightness -  | Long: next LCD page

// ── LCD I2C ───────────────────────────────────────────────────────────────────
#define LCD_I2C_ADDR         0x27
#define LCD_COLS             16
#define LCD_ROWS             2
#define LCD_REFRESH_INTERVAL_MS 500

// ── DHT11 ─────────────────────────────────────────────────────────────────────
#define DHT_TYPE             DHT11
#define DHT_READ_INTERVAL_MS 5000

// ── Lamp PWM via XY-MOS ───────────────────────────────────────────────────────
#define LAMP_PWM_CHANNEL    0
#define LAMP_PWM_FREQ       5000
#define LAMP_PWM_RESOLUTION 8
#define LAMP_DEFAULT_BRIGHTNESS 50  // %
#define LAMP_BRIGHTNESS_STEP    10  // % per tap
#define LAMP_FADE_INTERVAL_MS   15  // ms per duty-cycle step

// ── Touch sensor (TTP223, active HIGH) ───────────────────────────────────────
#define TOUCH_ACTIVE_HIGH        true
#define TOUCH_DEBOUNCE_MS        50
#define TOUCH_LONG_PRESS_MS      1000
#define TOUCH_REPEAT_INTERVAL_MS 350
