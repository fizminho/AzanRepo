# E-Solat API Integration Plan — Azan Box

Replaces the `aladhan.com` API (mentioned in `ESP32_AZAN_CLOCK_PLAN.md`) with the official **JAKIM e-Solat API**.

---

## API Reference

```
Base URL: https://www.e-solat.gov.my/index.php?r=esolatApi/takwimsolat
Full URL:  {baseurl}&zone={zone}&period={period}
Method:    POST (body: datestart=YYYY-MM-DD&dateend=YYYY-MM-DD  — only for period=duration)
```

### Period values

| period | Description |
|--------|-------------|
| `today` | Today only |
| `week` | Current week |
| `month` | Current month |
| `year` | **Full year ← use this** |
| `duration` | Custom date range (requires POST body) |

---

## Code Changes

### Default behaviour (what we want)

- period = `year`
- zone = user-selected (default `WLY01` — Kuala Lumpur)
- Called **once per year**, result saved to LittleFS as `/prayer_schedule.json`

### azan.js — new file (replaces the sample JS)

```js
const BASE_URL = "https://www.e-solat.gov.my/index.php?r=esolatApi/takwimsolat";

// Keyed by state label, each entry: [code, description]
const ZONES = {
  "Johor": [
    ["JHR01", "Pulau Aur dan Pulau Pemanggil"],
    ["JHR02", "Johor Bahru, Kota Tinggi, Mersing"],
    ["JHR03", "Kluang, Pontian"],
    ["JHR04", "Batu Pahat, Muar, Segamat, Gemas Johor"],
  ],
  "Kedah": [
    ["KDH01", "Kota Setar, Kubang Pasu, Pokok Sena (Daerah Kecil)"],
    ["KDH02", "Kuala Muda, Yan, Pendang"],
    ["KDH03", "Padang Terap, Sik"],
    ["KDH04", "Baling"],
    ["KDH05", "Bandar Baharu, Kulim"],
    ["KDH06", "Langkawi"],
    ["KDH07", "Puncak Gunung Jerai"],
  ],
  "Kelantan": [
    ["KTN01", "Bachok, Kota Bharu, Machang, Pasir Mas, Pasir Puteh, Tanah Merah, Tumpat, Kuala Krai, Mukim Chiku"],
    ["KTN03", "Gua Musang (Daerah Galas Dan Bertam), Jeli"],
  ],
  "Melaka": [
    ["MLK01", "Seluruh Negeri Melaka"],
  ],
  "Negeri Sembilan": [
    ["NGS01", "Tampin, Jempol"],
    ["NGS02", "Jelebu, Kuala Pilah, Port Dickson, Rembau, Seremban"],
  ],
  "Pahang": [
    ["PHG01", "Pulau Tioman"],
    ["PHG02", "Kuantan, Pekan, Rompin, Muadzam Shah"],
    ["PHG03", "Jerantut, Temerloh, Maran, Bera, Chenor, Jengka"],
    ["PHG04", "Bentong, Lipis, Raub"],
    ["PHG05", "Genting Sempah, Janda Baik, Bukit Tinggi"],
    ["PHG06", "Cameron Highlands, Genting Highlands, Bukit Fraser"],
  ],
  "Perlis": [
    ["PLS01", "Kangar, Padang Besar, Arau"],
  ],
  "Pulau Pinang": [
    ["PNG01", "Seluruh Negeri Pulau Pinang"],
  ],
  "Perak": [
    ["PRK01", "Tapah, Slim River, Tanjung Malim"],
    ["PRK02", "Kuala Kangsar, Sg. Siput (Daerah Kecil), Ipoh, Batu Gajah, Kampar"],
    ["PRK03", "Lenggong, Pengkalan Hulu, Grik"],
    ["PRK04", "Temengor, Belum"],
    ["PRK05", "Kg Gajah, Teluk Intan, Bagan Datuk, Seri Iskandar, Beruas, Parit, Lumut, Sitiawan, Pulau Pangkor"],
    ["PRK06", "Selama, Taiping, Bagan Serai, Parit Buntar"],
    ["PRK07", "Bukit Larut"],
  ],
  "Sabah": [
    ["SBH01", "Bahagian Sandakan (Timur), Bukit Garam, Semawang, Temanggong, Tambisan, Bandar Sandakan, Sukau"],
    ["SBH02", "Beluran, Telupid, Pinangah, Terusan, Kuamut, Bahagian Sandakan (Barat)"],
    ["SBH03", "Lahad Datu, Silabukan, Kunak, Sahabat, Semporna, Tungku, Bahagian Tawau (Timur)"],
    ["SBH04", "Bandar Tawau, Balong, Merotai, Kalabakan, Bahagian Tawau (Barat)"],
    ["SBH05", "Kudat, Kota Marudu, Pitas, Pulau Banggi, Bahagian Kudat"],
    ["SBH06", "Gunung Kinabalu"],
    ["SBH07", "Kota Kinabalu, Ranau, Kota Belud, Tuaran, Penampang, Papar, Putatan, Bahagian Pantai Barat"],
    ["SBH08", "Pensiangan, Keningau, Tambunan, Nabawan, Bahagian Pendalaman (Atas)"],
    ["SBH09", "Beaufort, Kuala Penyu, Sipitang, Tenom, Long Pa Sia, Membakut, Weston, Bahagian Pendalaman (Bawah)"],
  ],
  "Selangor": [
    ["SGR01", "Gombak, Petaling, Sepang, Hulu Langat, Hulu Selangor, S.Alam"],
    ["SGR02", "Kuala Selangor, Sabak Bernam"],
    ["SGR03", "Klang, Kuala Langat"],
  ],
  "Sarawak": [
    ["SWK01", "Limbang, Lawas, Sundar, Trusan"],
    ["SWK02", "Miri, Niah, Bekenu, Sibuti, Marudi"],
    ["SWK03", "Pandan, Belaga, Suai, Tatau, Sebauh, Bintulu"],
    ["SWK04", "Sibu, Mukah, Dalat, Song, Igan, Oya, Balingian, Kanowit, Kapit"],
    ["SWK05", "Sarikei, Matu, Julau, Rajang, Daro, Bintangor, Belawai"],
    ["SWK06", "Lubok Antu, Sri Aman, Roban, Debak, Kabong, Lingga, Engkelili, Betong, Spaoh, Pusa, Saratok"],
    ["SWK07", "Serian, Simunjan, Samarahan, Sebuyau, Meludam"],
    ["SWK08", "Kuching, Bau, Lundu, Sematan"],
    ["SWK09", "Zon Khas (Kampung Patarikan)"],
  ],
  "Terengganu": [
    ["TRG01", "Kuala Terengganu, Marang, Kuala Nerus"],
    ["TRG02", "Besut, Setiu"],
    ["TRG03", "Hulu Terengganu"],
    ["TRG04", "Dungun, Kemaman"],
  ],
  "Wilayah Persekutuan": [
    ["WLY01", "Kuala Lumpur, Putrajaya"],
    ["WLY02", "Labuan"],
  ],
};

let selectedZone = "WLY01"; // default — Kuala Lumpur

async function fetchYearSchedule(zone = selectedZone) {
  const url = `${BASE_URL}&zone=${zone}&period=year`;
  const res = await fetch(url, { method: "POST" });
  if (!res.ok) throw new Error(`HTTP ${res.status}`);
  return res.json();
}

// Populate zone dropdown with optgroups and wire up change handler
window.addEventListener("DOMContentLoaded", () => {
  const sel = document.getElementById("zone");
  Object.entries(ZONES).forEach(([state, zones]) => {
    const group = document.createElement("optgroup");
    group.label = state;
    zones.forEach(([code, desc]) => {
      const opt = document.createElement("option");
      opt.value = code;
      opt.text = `${code} — ${desc}`;
      if (code === selectedZone) opt.selected = true;
      group.appendChild(opt);
    });
    sel.appendChild(group);
  });

  sel.addEventListener("change", () => { selectedZone = sel.value; });

  document.getElementById("fetch-btn").addEventListener("click", async () => {
    document.getElementById("result").textContent = "Loading...";
    try {
      const data = await fetchYearSchedule();
      document.getElementById("result").textContent = JSON.stringify(data, null, 2);
    } catch (e) {
      document.getElementById("result").textContent = `Error: ${e.message}`;
    }
  });
});
```

Key differences from the sample JS:

| Sample JS | This implementation |
|-----------|---------------------|
| `period` selectable via UI | Fixed to `year` |
| `XMLHttpRequest` | `fetch` (async/await) |
| `window.onload` | `DOMContentLoaded` |
| No default zone highlighted | `WLY01` pre-selected |
| Duration fields included | Removed (not needed) |

---

## ESP32 Firmware Changes

Replace the `aladhan.com` fetch in `ESP32_AZAN_CLOCK_PLAN.md` with:

```cpp
// In fetchPrayerSchedule():
String url = "https://www.e-solat.gov.my/index.php?r=esolatApi/takwimsolat"
             "&zone=" + config.zone + "&period=year";

HTTPClient http;
http.begin(url);
http.addHeader("Content-Type", "application/x-www-form-urlencoded");
int code = http.POST("");          // POST with empty body for period=year
String payload = http.getString();
http.end();
```

### config.json — add zone field

```json
{
  "zone": "WLY01",
  "volume": 20
}
```

Zone is configurable from the web settings page — no reflash needed.

### Response parsing

Actual API response shape (confirmed from sample):

```json
{
  "status": "OK!",
  "serverTime": "2019-11-11 21:47:22",
  "periodType": "year",
  "lang": "ms_my",
  "zone": "WLY01",
  "prayerTime": [
    {
      "hijri": "1441-03-14",
      "date": "11-Nov-2019",
      "day": "Monday",
      "imsak":   "05:26:00",
      "fajr":    "05:36:00",
      "syuruk":  "06:56:00",
      "dhuhr":   "12:57:00",
      "asr":     "16:18:00",
      "maghrib": "18:55:00",
      "isha":    "20:07:00"
    }
  ]
}
```

> ⚠️ Times are `HH:MM:SS` — strip the seconds before storing.
> `imsak` and `syuruk` are present but **not used** for azan playback.

Fields to keep per day: `fajr`, `dhuhr`, `asr`, `maghrib`, `isha`.
Date key: convert `"11-Nov-2019"` → `"2019-11-11"` (ISO format, easier to sort/lookup).

Flatten and save to LittleFS:

```cpp
// Target format in /prayer_schedule.json:
// { "2019-11-11": ["05:36","12:57","16:18","18:55","20:07"], ... }

// Date conversion: "11-Nov-2019" → "2019-11-11"
// Time strip:      "05:36:00"    → "05:36"

const char* MONTHS[] = {
  "","Jan","Feb","Mar","Apr","May","Jun",
  "Jul","Aug","Sep","Oct","Nov","Dec"
};

String convertDate(const char* d) {
  // d = "11-Nov-2019"
  char day[3], mon[4], year[5];
  sscanf(d, "%2s-%3s-%4s", day, mon, year);
  int m = 0;
  for (int i = 1; i <= 12; i++)
    if (strcmp(mon, MONTHS[i]) == 0) { m = i; break; }
  char out[11];
  sprintf(out, "%s-%02d-%s", year, m, day);
  return String(out); // "2019-11-11"
}

String stripSeconds(const char* t) {
  // t = "05:36:00" → "05:36"
  return String(t).substring(0, 5);
}
```

This keeps the stored JSON small (~9KB for a full year).

---

## Zone Reference

### Johor
| Code | Description |
|------|-------------|
| JHR01 | Pulau Aur dan Pulau Pemanggil |
| JHR02 | Johor Bahru, Kota Tinggi, Mersing |
| JHR03 | Kluang, Pontian |
| JHR04 | Batu Pahat, Muar, Segamat, Gemas Johor |

### Kedah
| Code | Description |
|------|-------------|
| KDH01 | Kota Setar, Kubang Pasu, Pokok Sena (Daerah Kecil) |
| KDH02 | Kuala Muda, Yan, Pendang |
| KDH03 | Padang Terap, Sik |
| KDH04 | Baling |
| KDH05 | Bandar Baharu, Kulim |
| KDH06 | Langkawi |
| KDH07 | Puncak Gunung Jerai |

### Kelantan
| Code | Description |
|------|-------------|
| KTN01 | Bachok, Kota Bharu, Machang, Pasir Mas, Pasir Puteh, Tanah Merah, Tumpat, Kuala Krai, Mukim Chiku |
| KTN03 | Gua Musang (Daerah Galas Dan Bertam), Jeli |

### Melaka
| Code | Description |
|------|-------------|
| MLK01 | Seluruh Negeri Melaka |

### Negeri Sembilan
| Code | Description |
|------|-------------|
| NGS01 | Tampin, Jempol |
| NGS02 | Jelebu, Kuala Pilah, Port Dickson, Rembau, Seremban |

### Pahang
| Code | Description |
|------|-------------|
| PHG01 | Pulau Tioman |
| PHG02 | Kuantan, Pekan, Rompin, Muadzam Shah |
| PHG03 | Jerantut, Temerloh, Maran, Bera, Chenor, Jengka |
| PHG04 | Bentong, Lipis, Raub |
| PHG05 | Genting Sempah, Janda Baik, Bukit Tinggi |
| PHG06 | Cameron Highlands, Genting Highlands, Bukit Fraser |

### Perlis
| Code | Description |
|------|-------------|
| PLS01 | Kangar, Padang Besar, Arau |

### Pulau Pinang
| Code | Description |
|------|-------------|
| PNG01 | Seluruh Negeri Pulau Pinang |

### Perak
| Code | Description |
|------|-------------|
| PRK01 | Tapah, Slim River, Tanjung Malim |
| PRK02 | Kuala Kangsar, Sg. Siput (Daerah Kecil), Ipoh, Batu Gajah, Kampar |
| PRK03 | Lenggong, Pengkalan Hulu, Grik |
| PRK04 | Temengor, Belum |
| PRK05 | Kg Gajah, Teluk Intan, Bagan Datuk, Seri Iskandar, Beruas, Parit, Lumut, Sitiawan, Pulau Pangkor |
| PRK06 | Selama, Taiping, Bagan Serai, Parit Buntar |
| PRK07 | Bukit Larut |

### Sabah
| Code | Description |
|------|-------------|
| SBH01 | Bahagian Sandakan (Timur), Bukit Garam, Semawang, Temanggong, Tambisan, Bandar Sandakan, Sukau |
| SBH02 | Beluran, Telupid, Pinangah, Terusan, Kuamut, Bahagian Sandakan (Barat) |
| SBH03 | Lahad Datu, Silabukan, Kunak, Sahabat, Semporna, Tungku, Bahagian Tawau (Timur) |
| SBH04 | Bandar Tawau, Balong, Merotai, Kalabakan, Bahagian Tawau (Barat) |
| SBH05 | Kudat, Kota Marudu, Pitas, Pulau Banggi, Bahagian Kudat |
| SBH06 | Gunung Kinabalu |
| SBH07 | Kota Kinabalu, Ranau, Kota Belud, Tuaran, Penampang, Papar, Putatan, Bahagian Pantai Barat |
| SBH08 | Pensiangan, Keningau, Tambunan, Nabawan, Bahagian Pendalaman (Atas) |
| SBH09 | Beaufort, Kuala Penyu, Sipitang, Tenom, Long Pa Sia, Membakut, Weston, Bahagian Pendalaman (Bawah) |

### Selangor
| Code | Description |
|------|-------------|
| SGR01 | Gombak, Petaling, Sepang, Hulu Langat, Hulu Selangor, S.Alam |
| SGR02 | Kuala Selangor, Sabak Bernam |
| SGR03 | Klang, Kuala Langat |

### Sarawak
| Code | Description |
|------|-------------|
| SWK01 | Limbang, Lawas, Sundar, Trusan |
| SWK02 | Miri, Niah, Bekenu, Sibuti, Marudi |
| SWK03 | Pandan, Belaga, Suai, Tatau, Sebauh, Bintulu |
| SWK04 | Sibu, Mukah, Dalat, Song, Igan, Oya, Balingian, Kanowit, Kapit |
| SWK05 | Sarikei, Matu, Julau, Rajang, Daro, Bintangor, Belawai |
| SWK06 | Lubok Antu, Sri Aman, Roban, Debak, Kabong, Lingga, Engkelili, Betong, Spaoh, Pusa, Saratok |
| SWK07 | Serian, Simunjan, Samarahan, Sebuyau, Meludam |
| SWK08 | Kuching, Bau, Lundu, Sematan |
| SWK09 | Zon Khas (Kampung Patarikan) |

### Terengganu
| Code | Description |
|------|-------------|
| TRG01 | Kuala Terengganu, Marang, Kuala Nerus |
| TRG02 | Besut, Setiu |
| TRG03 | Hulu Terengganu |
| TRG04 | Dungun, Kemaman |

### Wilayah Persekutuan
| Code | Description |
|------|-------------|
| WLY01 | Kuala Lumpur, Putrajaya |
| WLY02 | Labuan |

---

## What Changes vs Original Plan

| Original plan | Updated |
|---------------|---------|
| `api.aladhan.com` | `e-solat.gov.my` (JAKIM official) |
| `method=11` param | `zone=` param |
| GET request | POST request |
| lat/long based | Zone code based |
| No zone selection | Zone selectable from web UI + saved to config |
