# RGB LED Indicator Plan — Azan Box

Uses the built-in RGB LED on the ESP32-S3 Robotronik board (WS2812 addressable LED, typically on GPIO 48).

---

## LED States — Full Table

| Priority | State | Colour | Pattern | Condition |
|----------|-------|--------|---------|-----------|
| 1 | **Azan playing** | 🟢 Green | Slow pulse (1s on / 1s off) | Any azan track (0001–0006) playing |
| 2 | **Audio playing** | 🔵 Blue | Slow pulse (1s on / 1s off) | Any non-azan track playing |
| 3 | **UI accessed** | 🟡 Yellow | Solid ON while connected | Active HTTP request on web UI |
| 4 | **OTA update** | 🟣 Purple | Fast blink (100ms) | OTA in progress |
| 5 | **Fetching schedule** | 🔵 Blue | Fast blink (200ms) | Downloading prayer schedule from API |
| 6 | **Wi-Fi connected** | 🟢 Green | Single 500ms flash, then OFF | Just connected to Wi-Fi |
| 7 | **Wi-Fi hotspot (AP mode)** | 🟡 Yellow | Slow blink (500ms) | WiFiManager AP active, waiting for config |
| 8 | **Internet down** | 🔴 Red | Double blink every 3s | Wi-Fi connected but no internet / API failed |
| 9 | **NTP sync failed** | 🔴 Red | Triple blink every 3s | Could not get time from NTP |
| 10 | **DFPlayer error** | 🔴 Red | Solid ON | DFPlayer not responding at boot |
| 11 | **SD card missing** | 🟠 Orange | Solid ON | SD card not detected by DFPlayer |
| 12 | **Idle / standby** | OFF | — | Everything OK, waiting for next event |

> Priority order matters — if two states are active at once, the higher priority wins.
> e.g. OTA update overrides UI access indicator.

---

## Debug Blink Codes (Red)

For error states, blink count identifies the problem without needing serial monitor:

| Blink count (repeats every 3s) | Meaning |
|-------------------------------|---------|
| 1 blink | Generic Wi-Fi error |
| 2 blinks | Internet down / API unreachable |
| 3 blinks | NTP sync failed |
| 4 blinks | LittleFS mount failed |
| 5 blinks | `config.json` parse error |
| Solid ON (red) | DFPlayer not responding |
| Solid ON (orange) | SD card missing |

---

## Firmware Implementation

### Setup

```cpp
#include <Adafruit_NeoPixel.h>

#define LED_PIN   48   // GPIO48 on Robotronik ESP32-S3
#define LED_COUNT  1

Adafruit_NeoPixel led(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void ledSetup() {
  led.begin();
  led.setBrightness(80); // 0-255, keep low — it's bright
  led.clear();
  led.show();
}
```

### Colour constants

```cpp
#define COL_OFF       led.Color(0,   0,   0)
#define COL_GREEN     led.Color(0,   180, 0)
#define COL_BLUE      led.Color(0,   0,   180)
#define COL_YELLOW    led.Color(180, 120, 0)
#define COL_RED       led.Color(180, 0,   0)
#define COL_ORANGE    led.Color(180, 60,  0)
#define COL_PURPLE    led.Color(120, 0,   180)
```

### State enum

```cpp
enum LedState {
  LED_IDLE,
  LED_WIFI_CONNECTING,
  LED_WIFI_HOTSPOT,
  LED_WIFI_OK,
  LED_INTERNET_DOWN,
  LED_NTP_FAILED,
  LED_FETCHING,
  LED_AZAN_PLAYING,
  LED_AUDIO_PLAYING,
  LED_UI_ACTIVE,
  LED_OTA,
  LED_DFPLAYER_ERROR,
  LED_SD_MISSING,
  LED_FS_ERROR,
  LED_CONFIG_ERROR,
};

LedState currentLedState = LED_IDLE;

void setLedState(LedState state) {
  currentLedState = state;
}
```

### LED update loop

Call `ledTick()` from `loop()` — it is non-blocking, uses `millis()` only.

```cpp
void ledTick() {
  static uint32_t lastMs = 0;
  static bool     ledOn  = false;
  static int      blinkCount = 0;
  static int      blinkTarget = 0;
  uint32_t now = millis();

  switch (currentLedState) {

    case LED_IDLE:
      led.setPixelColor(0, COL_OFF); break;

    case LED_AZAN_PLAYING:
      // slow pulse green — 1s on / 1s off
      if (now - lastMs >= 1000) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_GREEN : COL_OFF); break;

    case LED_AUDIO_PLAYING:
      // slow pulse blue
      if (now - lastMs >= 1000) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_BLUE : COL_OFF); break;

    case LED_UI_ACTIVE:
      led.setPixelColor(0, COL_YELLOW); break;

    case LED_OTA:
      // fast blink purple
      if (now - lastMs >= 100) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_PURPLE : COL_OFF); break;

    case LED_FETCHING:
      // fast blink blue
      if (now - lastMs >= 200) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_BLUE : COL_OFF); break;

    case LED_WIFI_HOTSPOT:
      // slow blink yellow
      if (now - lastMs >= 500) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_YELLOW : COL_OFF); break;

    case LED_DFPLAYER_ERROR:
      led.setPixelColor(0, COL_RED); break;

    case LED_SD_MISSING:
      led.setPixelColor(0, COL_ORANGE); break;

    // Debug blink codes — red, N blinks every 3s
    case LED_INTERNET_DOWN:   blinkTarget = 2; goto debug_blink;
    case LED_NTP_FAILED:      blinkTarget = 3; goto debug_blink;
    case LED_FS_ERROR:        blinkTarget = 4; goto debug_blink;
    case LED_CONFIG_ERROR:    blinkTarget = 5; goto debug_blink;

    debug_blink: {
      // N quick red blinks (150ms on/off), then off for remainder of 3s window
      uint32_t cycle = now % 3000;
      uint32_t blinkWindow = blinkTarget * 300; // each blink = 300ms
      if (cycle < blinkWindow) {
        bool on = (cycle % 300) < 150;
        led.setPixelColor(0, on ? COL_RED : COL_OFF);
      } else {
        led.setPixelColor(0, COL_OFF);
      }
      break;
    }

    default:
      led.setPixelColor(0, COL_OFF); break;
  }

  led.show();
}
```

### Usage throughout firmware

```cpp
// Boot sequence
ledSetup();
setLedState(LED_WIFI_CONNECTING);   // yellow blink while connecting

// WiFiManager callback — AP mode opened
setLedState(LED_WIFI_HOTSPOT);

// Wi-Fi connected
setLedState(LED_WIFI_OK);           // single flash handled separately, then IDLE
delay(500); setLedState(LED_IDLE);

// Fetching schedule
setLedState(LED_FETCHING);
fetchPrayerSchedule();
setLedState(LED_IDLE);

// Internet check failed
setLedState(LED_INTERNET_DOWN);     // 2 red blinks every 3s

// NTP failed
setLedState(LED_NTP_FAILED);        // 3 red blinks every 3s

// DFPlayer init failed
setLedState(LED_DFPLAYER_ERROR);    // solid red

// SD card missing
setLedState(LED_SD_MISSING);        // solid orange

// Playing audio
void playTrack(int file) {
  bool isAzan = (file >= 1 && file <= 6);
  setLedState(isAzan ? LED_AZAN_PLAYING : LED_AUDIO_PLAYING);
  dfplayer.volume(isAzan ? volumeAzan : volumeGeneral);
  dfplayer.play(file);
}

// When DFPlayer finishes (poll dfplayer.available())
if (dfplayer.available()) {
  uint8_t type = dfplayer.readType();
  if (type == DFPlayerPlayFinished) setLedState(LED_IDLE);
}

// Web UI request start/end
server.onNotFound([](AsyncWebServerRequest* req) {
  setLedState(LED_UI_ACTIVE);
  // ... handle request ...
  setLedState(LED_IDLE);
});

// OTA
ArduinoOTA.onStart([]() { setLedState(LED_OTA); });
ArduinoOTA.onEnd([]()   { setLedState(LED_IDLE); });
```

---

## Library

Uses `Adafruit_NeoPixel` — install via Arduino Library Manager:

```
Adafruit NeoPixel  by Adafruit
```

No extra wiring needed — LED is already on the board at GPIO 48.

---

## Quick Reference Card

```
GREEN  slow pulse  → Azan playing
BLUE   slow pulse  → Audio/zikir playing
BLUE   fast blink  → Fetching schedule
YELLOW solid       → Someone on web UI
YELLOW slow blink  → Hotspot mode (waiting for Wi-Fi setup)
PURPLE fast blink  → OTA update in progress
RED    2 blinks    → Internet down
RED    3 blinks    → NTP failed
RED    4 blinks    → Flash (LittleFS) error
RED    5 blinks    → Config file error
RED    solid       → DFPlayer not found
ORANGE solid       → SD card missing
OFF                → All good, standby
```
