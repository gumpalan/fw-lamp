# fw-lamp

Firmware ESP32 untuk **Room Lamp** — lampu tidur pintar berbasis LED 12V yang dilengkapi sensor suhu/kelembapan DHT11, tampilan LCD 16×2 I2C, tiga touch sensor sebagai kontrol fisik, dan integrasi MQTT ke layanan `svc-iot`.

---

## Fitur

| Fitur | Keterangan |
|---|---|
| **Lampu LED** | Kontrol ON/OFF + dimming halus (PWM via modul XY-MOS) |
| **Sleep Timer** | Mati otomatis: 15 / 30 / 60 menit |
| **Sensor DHT11** | Baca suhu (°C) dan kelembapan (%) setiap 5 detik |
| **LCD 16×2 I2C** | Tampilkan jam, suhu, kelembapan, status lampu, info jaringan |
| **3× Touch Sensor** | Kontrol fisik tap & long-press |
| **WiFi + NTP** | Sinkronisasi waktu otomatis setiap 24 jam (WIB, UTC+7) |
| **MQTT** | Kontrol & telemetri dua arah dengan broker `svc-iot` |

---

## Hardware

| Komponen | Keterangan |
|---|---|
| ESP32 DevKit V1 (30-pin) | Mikrokontroler utama |
| LCD 16×2 + I2C backpack | Tampilan informasi |
| DHT11 | Sensor suhu & kelembapan |
| 3× TTP223 Touch Sensor | Kontrol fisik (active HIGH) |
| Modul XY-MOS (MOSFET) | Driver PWM untuk LED 12V |
| Step-Down LM2596 | Konversi 12V → 5V untuk ESP32 & LCD |
| LED 12V (beberapa butir) | Lampu tidur utama |
| Adaptor 12V 1A | Sumber daya utama |

### Pinout

```text
GPIO  2  → Onboard LED (indikator WiFi)
GPIO 21  → LCD SDA
GPIO 22  → LCD SCL
GPIO 25  → XY-MOS gate (PWM lamp)
GPIO 27  → DHT11 data
GPIO 32  → Touch Sensor 1
GPIO 33  → Touch Sensor 2
GPIO 26  → Touch Sensor 3
```

> **Catatan daya:** LM2596 menerima input 12V dari adaptor dan menghasilkan 5V untuk ESP32 (pin VIN) dan LCD. Ground adaptor, LM2596, XY-MOS, dan ESP32 harus terhubung ke common ground.

---

## Kontrol Touch Sensor

| Sensor | Tap | Long Press (≥1 s) | Hold (repeat) |
|---|---|---|---|
| Touch 1 | Toggle lampu ON/OFF | Toggle backlight LCD | — |
| Touch 2 | Brightness +10% *(atau cycle timer di halaman TIMER)* | — | Brightness +10% |
| Touch 3 | Brightness −10% | Ganti halaman LCD | Brightness −10% |

### Halaman LCD

1. **MAIN** — Jam, suhu, kelembapan, status lampu.
2. **NETWORK** — Status WiFi, MQTT, IP, waktu NTP terakhir.
3. **TIMER** — Sisa waktu sleep timer.

---

## MQTT Topics

Device ID: `room-lamp-1`  
Semua payload berformat **scalar** (string/number), bukan JSON — sesuai konvensi `svc-iot`.

| Channel | Command Topic | State Topic | Tipe | Nilai |
|---|---|---|---|---|
| Lamp Power | `…/lamp/power/set` | `…/lamp/power/state` | boolean | `true` / `false` |
| Lamp Brightness | `…/lamp/brightness/set` | `…/lamp/brightness/state` | number | `1`–`100` (%) |
| LCD Backlight | `…/lcd/backlight/set` | `…/lcd/backlight/state` | boolean | `true` / `false` |
| Sleep Timer | `…/lamp/timer/set` | `…/lamp/timer/state` | number | `0`–`120` (menit) |
| Temperature | — | `…/sensor/temperature` | number | °C |
| Humidity | — | `…/sensor/humidity` | number | % |

**Prefix topic:** `gumpalan/room-lamp-1/`

Contoh publish dari App ke device:
```
Topic  : gumpalan/room-lamp-1/lamp/brightness/set
Payload: 75
```

---

## Struktur Project

```text
fw-lamp/
├── platformio.ini
├── include/
│   ├── Config.h           # Semua konstanta, pin, dan kredensial
│   ├── DeviceIoT.h        # Orchestrator utama
│   ├── NetworkManager.h   # WiFi + NTP
│   ├── MqttManager.h      # MQTT client (PubSubClient)
│   ├── SensorDHT.h        # Pembacaan DHT11
│   ├── LampController.h   # PWM dimming + sleep timer
│   ├── TouchController.h  # Debounce, tap, long-press, hold
│   └── DisplayManager.h   # LCD 16×2, multi-halaman
└── src/
    ├── main.cpp
    ├── DeviceIoT.cpp
    ├── NetworkManager.cpp
    ├── MqttManager.cpp
    ├── SensorDHT.cpp
    ├── LampController.cpp
    ├── TouchController.cpp
    └── DisplayManager.cpp
```

---

## Konfigurasi

Salin `include/Config.example.h` ke `include/Config.h` dan sesuaikan nilai berikut:

```cpp
// WiFi
#define WIFI_SSID     "nama-wifi"
#define WIFI_PASSWORD "password-wifi"

// MQTT Broker
#define MQTT_BROKER "192.168.x.x"
#define MQTT_PORT   1883
```

---

## Dependencies (PlatformIO)

```ini
lib_deps =
    marcoschwartz/LiquidCrystal_I2C@^1.1.4
    adafruit/DHT sensor library@^1.4.6
    adafruit/Adafruit Unified Sensor@^1.1.14
    knolleary/PubSubClient@^2.8
```

---

## Registrasi Device (`devices.yaml`)

Tambahkan definisi berikut ke `config/devices.yaml` pada layanan `svc-iot`:

```yaml
- id: "room-lamp"
  name: "Room Lamp"
  driver: "custom"
  channels:
    - id: "temperature"
      name: "Suhu"
      direction: "input"
      topic: "gumpalan/room-lamp-1/sensor/temperature"
      type: "number"
      unit: "°C"
      min: 0
      max: 50
      ui_hint: "gauge"

    - id: "humidity"
      name: "Kelembaban"
      direction: "input"
      topic: "gumpalan/room-lamp-1/sensor/humidity"
      type: "number"
      unit: "%"
      min: 0
      max: 100
      ui_hint: "gauge"

    - id: "lamp_power"
      name: "Power Lampu"
      direction: "bidirectional"
      command_topic: "gumpalan/room-lamp-1/lamp/power/set"
      state_topic: "gumpalan/room-lamp-1/lamp/power/state"
      type: "boolean"
      ui_hint: "toggle"

    - id: "lamp_brightness"
      name: "Kecerahan Lampu"
      direction: "bidirectional"
      command_topic: "gumpalan/room-lamp-1/lamp/brightness/set"
      state_topic: "gumpalan/room-lamp-1/lamp/brightness/state"
      type: "number"
      min: 1
      max: 100
      unit: "%"
      ui_hint: "slider"

    - id: "lcd_backlight"
      name: "Backlight LCD"
      direction: "bidirectional"
      command_topic: "gumpalan/room-lamp-1/lcd/backlight/set"
      state_topic: "gumpalan/room-lamp-1/lcd/backlight/state"
      type: "boolean"
      ui_hint: "toggle"

    - id: "sleep_timer"
      name: "Sleep Timer"
      direction: "bidirectional"
      command_topic: "gumpalan/room-lamp-1/lamp/timer/set"
      state_topic: "gumpalan/room-lamp-1/lamp/timer/state"
      type: "number"
      min: 0
      max: 120
      unit: "menit"
      ui_hint: "slider"
```

---

## Build & Upload

```bash
pio run              # Kompilasi
pio run -t upload    # Upload ke ESP32
pio device monitor   # Serial monitor (115200 baud)
```

---

## Arsitektur

Firmware mengikuti konvensi **modular OOP** dengan pola lifecycle `setup()` / `loop()` dan komunikasi antar modul menggunakan `std::function` callback (dependency injection via konstruktor).

```
DeviceIoT (orchestrator)
├── NetworkManager  → WiFi state machine + NTP sync
├── MqttManager     → PubSubClient wrapper, subscribe/publish
├── SensorDHT       → DHT11 non-blocking read
├── LampController  → ledc PWM fade + sleep timer
├── TouchController → debounce, tap, long-press, hold-repeat
└── DisplayManager  → LCD multi-page renderer
```

Tidak ada `delay()` dalam `loop()`. Semua timing menggunakan `millis()` dan state machine enum.
