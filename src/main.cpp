#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// ── Pins ────────────────────────────────────────────────────────────────────
#define LED_PIN    48   // Built-in WS2812 RGB LED on Robotronik ESP32-S3
#define LED_COUNT   1
#define BUZZER_PIN 43   // GPIO43 → buzzer +

// ── Objects ─────────────────────────────────────────────────────────────────
Adafruit_NeoPixel led(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// ── Buzzer tones — simulate azan vs general audio ────────────────────────────
// Azan:    higher pitch, longer beep pattern
// General: lower pitch, short beep
#define TONE_AZAN    1000  // Hz
#define TONE_GENERAL  600  // Hz
#define TONE_STOP       0

// ── LED state ────────────────────────────────────────────────────────────────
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
  LED_CONFIG_ERROR
};

LedState currentLedState = LED_IDLE;

void setLedState(LedState s) { currentLedState = s; }

// ── Colours ──────────────────────────────────────────────────────────────────
#define COL_OFF    led.Color(0,   0,   0)
#define COL_GREEN  led.Color(0,   180, 0)
#define COL_BLUE   led.Color(0,   0,   180)
#define COL_YELLOW led.Color(180, 120, 0)
#define COL_RED    led.Color(180, 0,   0)
#define COL_ORANGE led.Color(180, 60,  0)
#define COL_PURPLE led.Color(120, 0,   180)

// ── LED tick (non-blocking) ──────────────────────────────────────────────────
void ledTick() {
  static uint32_t lastMs = 0;
  static bool     ledOn  = false;
  uint32_t now = millis();
  int blinkTarget = 0;

  switch (currentLedState) {

    case LED_IDLE:
      led.setPixelColor(0, COL_OFF);
      break;

    case LED_AZAN_PLAYING:
      if (now - lastMs >= 1000) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_GREEN : COL_OFF);
      break;

    case LED_AUDIO_PLAYING:
      if (now - lastMs >= 1000) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_BLUE : COL_OFF);
      break;

    case LED_UI_ACTIVE:
      led.setPixelColor(0, COL_YELLOW);
      break;

    case LED_OTA:
      if (now - lastMs >= 100) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_PURPLE : COL_OFF);
      break;

    case LED_FETCHING:
      if (now - lastMs >= 200) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_BLUE : COL_OFF);
      break;

    case LED_WIFI_CONNECTING:
    case LED_WIFI_HOTSPOT:
      if (now - lastMs >= 500) { lastMs = now; ledOn = !ledOn; }
      led.setPixelColor(0, ledOn ? COL_YELLOW : COL_OFF);
      break;

    case LED_WIFI_OK:
      led.setPixelColor(0, COL_GREEN);
      break;

    case LED_DFPLAYER_ERROR:
      led.setPixelColor(0, COL_RED);
      break;

    case LED_SD_MISSING:
      led.setPixelColor(0, COL_ORANGE);
      break;

    // Debug blink codes — N red blinks every 3 s
    case LED_INTERNET_DOWN: blinkTarget = 2; goto debug_blink;
    case LED_NTP_FAILED:    blinkTarget = 3; goto debug_blink;
    case LED_FS_ERROR:      blinkTarget = 4; goto debug_blink;
    case LED_CONFIG_ERROR:  blinkTarget = 5; goto debug_blink;

    debug_blink: {
      uint32_t cycle  = now % 3000;
      uint32_t window = (uint32_t)blinkTarget * 300;
      if (cycle < window) {
        led.setPixelColor(0, (cycle % 300) < 150 ? COL_RED : COL_OFF);
      } else {
        led.setPixelColor(0, COL_OFF);
      }
      break;
    }

    default:
      led.setPixelColor(0, COL_OFF);
      break;
  }

  led.show();
}

// ── Play helper ──────────────────────────────────────────────────────────────
void playTrack(int file) {
  bool isAzan = (file >= 1 && file <= 6);
  setLedState(isAzan ? LED_AZAN_PLAYING : LED_AUDIO_PLAYING);
  tone(BUZZER_PIN, isAzan ? TONE_AZAN : TONE_GENERAL, isAzan ? 2000 : 800);
  Serial.printf("[BUZZ] track %d  freq %d Hz\n", file, isAzan ? TONE_AZAN : TONE_GENERAL);
}

void stopPlayback() {
  noTone(BUZZER_PIN);
  setLedState(LED_IDLE);
  Serial.println("[STOP]");
}

// ── Setup ────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  Serial.println("\n=== Azan Box — Wokwi Test ===");

  // Buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  // LED
  led.begin();
  led.setBrightness(80);
  led.clear();
  led.show();

  // Simulate boot LED sequence
  Serial.println("[LED] Wi-Fi connecting...");
  setLedState(LED_WIFI_CONNECTING);
  unsigned long t = millis();
  while (millis() - t < 2000) ledTick();   // show yellow blink for 2 s

  Serial.println("[LED] Wi-Fi OK");
  setLedState(LED_WIFI_OK);
  t = millis();
  while (millis() - t < 500) ledTick();    // green flash 500 ms
  setLedState(LED_IDLE);

  // Simulate fetching schedule
  Serial.println("[LED] Fetching schedule...");
  setLedState(LED_FETCHING);
  t = millis();
  while (millis() - t < 2000) ledTick();
  setLedState(LED_IDLE);
  Serial.println("[LED] Idle — ready");

  Serial.println("\nSerial commands:");
  Serial.println("  1-9  → play track N");
  Serial.println("  s    → stop");
  Serial.println("  u    → simulate UI access");
  Serial.println("  o    → simulate OTA");
  Serial.println("  e    → simulate internet down (2 red blinks)");
  Serial.println("  n    → simulate NTP failed  (3 red blinks)");
  Serial.println("  i    → simulate idle");
}

// ── Loop ─────────────────────────────────────────────────────────────────────
void loop() {
  ledTick();

  // Serial command handler for Wokwi testing
  if (Serial.available()) {
    char c = Serial.read();
    if (c >= '1' && c <= '9') {
      playTrack(c - '0');
    } else if (c == 's') {
      stopPlayback();
    } else if (c == 'u') {
      setLedState(LED_UI_ACTIVE);
      Serial.println("[LED] UI active (yellow solid)");
    } else if (c == 'o') {
      setLedState(LED_OTA);
      Serial.println("[LED] OTA (purple fast blink)");
    } else if (c == 'e') {
      setLedState(LED_INTERNET_DOWN);
      Serial.println("[LED] Internet down (2 red blinks)");
    } else if (c == 'n') {
      setLedState(LED_NTP_FAILED);
      Serial.println("[LED] NTP failed (3 red blinks)");
    } else if (c == 'i') {
      setLedState(LED_IDLE);
      Serial.println("[LED] Idle");
    }
  }
}
