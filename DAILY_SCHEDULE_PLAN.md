# Daily Audio Schedule Feature Plan — Azan Box

A full 24-hour audio schedule beyond the 5 azans. Every item is individually toggleable from the web UI and persisted in `config.json`.

---

## Schedule Overview

Two trigger types exist:

- **Fixed time** — fires at a hardcoded clock time (e.g. `03:00`)
- **Prayer-relative** — fires N minutes before/after a prayer time fetched from the schedule

| # | Trigger | Label | File |
|---|---------|-------|------|
| 01 | `00:00` fixed | Tengah Malam — Zikir: Astaghfirullah Hal 'Azim | `0010.mp3` |
| 02 | `03:00` fixed | Zikir: Taubat Nasuha & Peringatan Tahajjud | `0011.mp3` |
| 03 | `fajr + 0` | Azan Subuh | `0001.mp3` |
| 04 | `fajr + 30` | Surah Yasin | `0012.mp3` |
| 05 | `syuruk + 0` | Isyarat Penggera Syuruk | `0013.mp3` |
| 06 | `syuruk + 30` | Asma Ul Husna | `0014.mp3` |
| 07 | `08:00` fixed | Doa Dhuha | `0015.mp3` |
| 08 | `09:00` fixed | Zikir: La Hawla Wala | `0016.mp3` |
| 09 | `10:00` fixed | Zikir: Subhanallah | `0017.mp3` |
| 10 | `11:00` fixed | Zikir: Hasbi Rabbi | `0018.mp3` |
| 11 | `dhuhr - 60` (Jumaat only) | Surah Al-Kahfi (Ayat 1-10 & 101-110) | `0019.mp3` |
| 12 | `dhuhr - 15` | Surah Ar-Rahman | `0020.mp3` |
| 13 | `dhuhr + 0` | Azan Zohor | `0002.mp3` |
| 14 | `14:00` fixed | Zikir: La Ilaha Illa Anta | `0021.mp3` |
| 15 | `15:00` fixed | Zikir: La Ilaha Illallah | `0022.mp3` |
| 16 | `asr + 0` | Azan Asar | `0003.mp3` |
| 17 | `asr + 20` | Surah Al-Waqiah | `0023.mp3` |
| 18 | `maghrib - 30` | Doa Ruqyah | `0024.mp3` |
| 19 | `maghrib + 0` | Azan Maghrib | `0004.mp3` |
| 20 | `isha + 0` | Azan Isyak | `0005.mp3` |
| 21 | `isha + 30` | Surah Al-Mulk | `0025.mp3` |
| 22 | `22:00` fixed | Selawat Tafrijiyah | `0026.mp3` |
| 23 | `23:00` fixed | Selawat Syifa | `0027.mp3` |

> `syuruk` is kept in the stored schedule specifically to support items 05 and 06.
> Update `/prayer_schedule.json` format to include `syuruk`:
> ```
> "2025-01-01": ["05:36","07:09","13:13","16:37","19:17","20:29"]
>                  fajr   syuruk  dhuhr   asr   maghrib  isha
> ```

---

## SD Card File Layout

```
SD card /
├── 0001.mp3   Azan Subuh (Fajr)
├── 0002.mp3   Azan Zohor
├── 0003.mp3   Azan Asar
├── 0004.mp3   Azan Maghrib
├── 0005.mp3   Azan Isyak
├── 0006.mp3   Azan Subuh — Ramadan variant
├── 0010.mp3   Tengah Malam — Zikir Astaghfirullah
├── 0011.mp3   Zikir Taubat Nasuha & Tahajjud
├── 0012.mp3   Surah Yasin
├── 0013.mp3   Isyarat Penggera Syuruk
├── 0014.mp3   Asma Ul Husna
├── 0015.mp3   Doa Dhuha
├── 0016.mp3   Zikir La Hawla Wala
├── 0017.mp3   Zikir Subhanallah
├── 0018.mp3   Zikir Hasbi Rabbi
├── 0019.mp3   Surah Al-Kahfi (Ayat 1-10 & 101-110)
├── 0020.mp3   Surah Ar-Rahman
├── 0021.mp3   Zikir La Ilaha Illa Anta
├── 0022.mp3   Zikir La Ilaha Illallah
├── 0023.mp3   Surah Al-Waqiah
├── 0024.mp3   Doa Ruqyah
├── 0025.mp3   Surah Al-Mulk
├── 0026.mp3   Selawat Tafrijiyah
└── 0027.mp3   Selawat Syifa
```

---

## config.json — Schedule Toggles

Each schedule item has an `id` matching the table above. `enabled: true/false` is what the web UI toggles.
Volume is split into two levels — azan plays louder than background zikir/surah by default.

```json
{
  "zone": "WLY01",
  "volume_azan": 25,
  "volume_general": 15,
  "schedule": [
    { "id": "01", "enabled": true },
    { "id": "02", "enabled": true },
    { "id": "03", "enabled": true },
    { "id": "04", "enabled": true },
    { "id": "05", "enabled": true },
    { "id": "06", "enabled": true },
    { "id": "07", "enabled": true },
    { "id": "08", "enabled": true },
    { "id": "09", "enabled": true },
    { "id": "10", "enabled": true },
    { "id": "11", "enabled": true },
    { "id": "12", "enabled": true },
    { "id": "13", "enabled": true },
    { "id": "14", "enabled": true },
    { "id": "15", "enabled": true },
    { "id": "16", "enabled": true },
    { "id": "17", "enabled": true },
    { "id": "18", "enabled": true },
    { "id": "19", "enabled": true },
    { "id": "20", "enabled": true },
    { "id": "21", "enabled": true },
    { "id": "22", "enabled": true },
    { "id": "23", "enabled": true }
  ]
}
```

---

## ESP32 Firmware — Schedule Engine

### Volume

DFPlayer volume range is `0–30`. Two levels are stored in `config.json`:

| Key | Default | Used for |
|-----|---------|----------|
| `volume_azan` | `25` | Tracks `0001–0006` (all azans) |
| `volume_general` | `15` | All other tracks |

Volume is set on the DFPlayer **before** each play call, not globally at boot — so each track gets the right level automatically.

```cpp
int volumeAzan    = 25; // loaded from config.json
int volumeGeneral = 15;

void playTrack(int file) {
  bool isAzan = (file >= 1 && file <= 6);
  dfplayer.volume(isAzan ? volumeAzan : volumeGeneral);
  dfplayer.play(file);
}
```

Replace all `dfplayer.play(...)` calls with `playTrack(...)` throughout the firmware.

### Data structure

```cpp
enum TriggerType { FIXED, PRAYER_RELATIVE };
enum PrayerRef   { FAJR=0, SYURUK=1, DHUHR=2, ASR=3, MAGHRIB=4, ISHA=5 };

struct ScheduleItem {
  const char* id;
  TriggerType type;
  int         fixedHour;    // used if type == FIXED
  int         fixedMin;
  PrayerRef   prayer;       // used if type == PRAYER_RELATIVE
  int         offsetMin;    // negative = before, positive = after
  int         file;         // DFPlayer track number
  bool        jumaatOnly;   // true for item 11
  bool        enabled;      // loaded from config.json
};
```

### Static schedule table (firmware)

```cpp
ScheduleItem SCHEDULE[] = {
  { "01", FIXED,           0,  0, FAJR,    0,  10, false, true },
  { "02", FIXED,           3,  0, FAJR,    0,  11, false, true },
  { "03", PRAYER_RELATIVE, 0,  0, FAJR,    0,   1, false, true },
  { "04", PRAYER_RELATIVE, 0,  0, FAJR,   30,  12, false, true },
  { "05", PRAYER_RELATIVE, 0,  0, SYURUK,  0,  13, false, true },
  { "06", PRAYER_RELATIVE, 0,  0, SYURUK, 30,  14, false, true },
  { "07", FIXED,           8,  0, FAJR,    0,  15, false, true },
  { "08", FIXED,           9,  0, FAJR,    0,  16, false, true },
  { "09", FIXED,          10,  0, FAJR,    0,  17, false, true },
  { "10", FIXED,          11,  0, FAJR,    0,  18, false, true },
  { "11", PRAYER_RELATIVE, 0,  0, DHUHR, -60,  19, true,  true }, // Jumaat only
  { "12", PRAYER_RELATIVE, 0,  0, DHUHR, -15,  20, false, true },
  { "13", PRAYER_RELATIVE, 0,  0, DHUHR,   0,   2, false, true },
  { "14", FIXED,          14,  0, FAJR,    0,  21, false, true },
  { "15", FIXED,          15,  0, FAJR,    0,  22, false, true },
  { "16", PRAYER_RELATIVE, 0,  0, ASR,     0,   3, false, true },
  { "17", PRAYER_RELATIVE, 0,  0, ASR,    20,  23, false, true },
  { "18", PRAYER_RELATIVE, 0,  0, MAGHRIB,-30, 24, false, true },
  { "19", PRAYER_RELATIVE, 0,  0, MAGHRIB, 0,   4, false, true },
  { "20", PRAYER_RELATIVE, 0,  0, ISHA,    0,   5, false, true },
  { "21", PRAYER_RELATIVE, 0,  0, ISHA,   30,  25, false, true },
  { "22", FIXED,          22,  0, FAJR,    0,  26, false, true },
  { "23", FIXED,          23,  0, FAJR,    0,  27, false, true },
};
const int SCHEDULE_COUNT = 23;
```

### Daily schedule builder

Called once at midnight (or on boot) to compute today's fire times:

```cpp
struct FiredEvent {
  time_t fireAt;   // unix timestamp
  int    file;     // DFPlayer track
};

FiredEvent todayEvents[23];
int todayCount = 0;

void buildTodaySchedule(int prayerMins[6]) {
  // prayerMins[i] = minutes since midnight for each prayer
  // loaded from /prayer_schedule.json for today's date
  todayCount = 0;
  struct tm t = getTodayMidnight(); // local midnight as struct tm

  for (int i = 0; i < SCHEDULE_COUNT; i++) {
    ScheduleItem& s = SCHEDULE[i];
    if (!s.enabled) continue;
    if (s.jumaatOnly && getDayOfWeek() != 5) continue; // 5 = Friday

    int mins;
    if (s.type == FIXED) {
      mins = s.fixedHour * 60 + s.fixedMin;
    } else {
      mins = prayerMins[s.prayer] + s.offsetMin;
    }

    t.tm_hour = mins / 60;
    t.tm_min  = mins % 60;
    t.tm_sec  = 0;

    todayEvents[todayCount++] = { mktime(&t), s.file };
  }

  // sort by fireAt ascending
  // simple insertion sort — only 23 items
  for (int i = 1; i < todayCount; i++) {
    FiredEvent key = todayEvents[i];
    int j = i - 1;
    while (j >= 0 && todayEvents[j].fireAt > key.fireAt) {
      todayEvents[j+1] = todayEvents[j--];
    }
    todayEvents[j+1] = key;
  }
}
```

### Main loop timer logic

```cpp
int nextEventIdx = 0;

void loop() {
  time_t now = time(nullptr);

  if (nextEventIdx < todayCount && now >= todayEvents[nextEventIdx].fireAt) {
    playTrack(todayEvents[nextEventIdx].file); // sets correct volume before playing
    nextEventIdx++;
  }

  // Rebuild at midnight
  if (isNewDay()) {
    buildTodaySchedule(loadTodayPrayerMins());
    nextEventIdx = 0;
  }

  delay(500); // check twice per second — negligible CPU
}
```

---

## Web UI — Settings Page

The settings page served by `ESPAsyncWebServer` has two sections: volume controls and schedule toggles.

### Volume section

```html
<div class="setting-group">
  <label>Volume Azan (0–30)
    <input type="range" name="volume_azan" min="0" max="30" value="25">
    <span id="vol-azan-val">25</span>
  </label>
  <label>Volume Umum (0–30)
    <input type="range" name="volume_general" min="0" max="30" value="15">
    <span id="vol-gen-val">15</span>
  </label>
</div>
```

### Schedule toggles section

```html
<div class="schedule-item">
  <label>
    <input type="checkbox" name="01" checked>
    <span class="time">00:00</span>
    <span class="label">Tengah Malam — Zikir: Astaghfirullah Hal 'Azim</span>
  </label>
  <button type="button" onclick="previewTrack(10)">▶</button>
</div>
```

The `▶` button calls `previewTrack(file)` with the track number. It fires a GET to `/preview?track=10` — no form submit, no page reload.

```js
function previewTrack(track) {
  fetch(`/preview?track=${track}`);
}

function stopPlayback() {
  fetch('/stop');
}
```

Add a single global stop button at the top of the schedule section:

```html
<button type="button" onclick="stopPlayback()">⏹ Stop</button>
```

ESP32 handlers:

```cpp
server.on("/preview", HTTP_GET, [](AsyncWebServerRequest* req) {
  if (!req->hasParam("track")) { req->send(400); return; }
  int track = req->getParam("track")->value().toInt();
  playTrack(track);
  req->send(200, "text/plain", "OK");
});

server.on("/stop", HTTP_GET, [](AsyncWebServerRequest* req) {
  dfplayer.stop();
  req->send(200, "text/plain", "OK");
});
```

Both sections submit in one POST to `/settings`. The ESP32 handler updates `config.json`, applies volume immediately to the DFPlayer, and rebuilds today's schedule — no reboot needed.

```cpp
server.on("/settings", HTTP_POST, [](AsyncWebServerRequest* req) {
  // volume
  if (req->hasParam("volume_azan", true))
    volumeAzan = req->getParam("volume_azan", true)->value().toInt();
  if (req->hasParam("volume_general", true))
    volumeGeneral = req->getParam("volume_general", true)->value().toInt();

  // schedule toggles
  for (int i = 0; i < SCHEDULE_COUNT; i++)
    SCHEDULE[i].enabled = req->hasParam(String(SCHEDULE[i].id), true);

  saveConfig();
  buildTodaySchedule(loadTodayPrayerMins());
  nextEventIdx = findNextEvent();
  req->send(200, "text/plain", "OK");
});
```

---

## Key Design Decisions

| Decision | Reason |
|----------|--------|
| `syuruk` kept in stored schedule | Needed for Isyarat Penggera & Asma Ul Husna triggers |
| Sort events at build time, not loop time | Loop just checks `now >= fireAt` — zero overhead |
| Jumaat check in builder, not loop | Cleaner — item 11 simply doesn't appear in `todayEvents` on non-Fridays |
| Toggle saved to `config.json` | Survives reboot, no reflash needed |
| Rebuild on POST save | Changes take effect immediately without reboot |
| Two volume levels (`volume_azan` / `volume_general`) | Azan naturally louder than background zikir/surah |
| Volume set per-play, not at boot | Each track gets the right level without global state issues |
| Single `/settings` POST for volume + toggles | One save button covers everything |
