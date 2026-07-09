# 🕌 ESP32-S3 Azan Clock — Step-by-Step Guide (For Beginners)

> This guide is written for YOUR exact hardware based on the product images.
> Read every ⚠️ warning. Don't skip steps. Go slow.

---

## 📦 Your Hardware

| # | Item | Status | Important Notes |
|---|------|--------|-----------------|
| 1 | ESP32-S3-WROOM-1 (Robotronik) | ✅ Have | Has 2x USB-C ports, RGB LED, CH343P chip |
| 2 | DFPlayer Mini | 🛒 Buy | Small black board, SD slot on top, 16 pins |
| 3 | Speaker 3070 4Ω 3W (handsontec) | 🛒 Buy | Comes with XP2.0mm white connector + red/black wires |
| 4 | MicroSD card (max 32GB) | 🛒 Buy | Must be FAT32 formatted |
| 5 | Breadboard 830-tie | 🛒 Buy | |
| 6 | Dupont M-M wires x10 | 🛒 Buy | |
| 7 | 1kΩ resistor x1 | 🛒 Buy | Brown-Black-Red-Gold stripes |
| 8 | USB-C cable | 🛒 Buy | Use the **right USB-C port** (CH343P, for flashing) |

---

---

## 🧠 Before You Start — Understand These 3 Things

### Thing 1 — What is a breadboard?
A breadboard is a plastic board full of holes. Push wires and components in — no soldering needed.

```
  [+] red rail   ← ALL holes on this line are connected together → POWER
  [−] black rail ← ALL holes on this line are connected together → GROUND

  [  a b c d e  |gap|  f g h i j  ]  ← each row of 5 holes = connected
                                         left side and right side are NOT connected
```

### Thing 2 — VCC and GND
- **VCC / 3V3** = positive power (like + on a battery)
- **GND** = ground / negative (like − on a battery)
- Every component needs both to work

### Thing 3 — TX and RX
- **TX** = Transmit (sends data out)
- **RX** = Receive (takes data in)
- Rule: TX always connects to RX on the other side, and vice versa

---

## 🔍 Know Your Boards Before Wiring

### Your ESP32-S3 (Robotronik) — Pin Reference

Your board has pins on the LEFT side and RIGHT side. Looking at the board with the USB-C ports facing DOWN:

```
LEFT SIDE (top to bottom):        RIGHT SIDE (top to bottom):
  3V3                               GND
  3V3                               TX  ← use this for DFPlayer
  3V3                               RX  ← use this for DFPlayer
  5V                                ... (other GPIO pins)
  GND
  GND
  ...
```

> 💡 The board has a label printed next to each pin. Use a torch or phone camera to read them clearly.
> The TX and RX labels on the RIGHT side near the top are the ones you need.

> ⚠️ Your board has TWO USB-C ports:
> - **Left USB-C** = ESP32-S3 native USB (OTG) — use for power only or OTG
> - **Right USB-C** = CH343P serial chip — **use THIS one for uploading code**

### Your DFPlayer Mini — Pin Reference

The DFPlayer Mini has 8 pins on each side (16 total). With the SD card slot facing UP and pins facing you:

```
LEFT SIDE (top to bottom):    RIGHT SIDE (top to bottom):
  1. VCC  ← power in            16. GND  ← ground
  2. RX   ← receives from ESP   15. SPK_1 ← speaker wire
  3. TX   ← sends to ESP        14. GND
  4. DAC_R (optional)           13. SPK_2 ← speaker wire
  5. DAC_L (optional)           12. (ADKEY2)
  6. SPK_1 ← speaker wire       11. (ADKEY1)
  7. GND                        10. IO_2
  8. SPK_2 ← speaker wire        9. IO_1
```

> 💡 For this project you only need: VCC, GND, RX, TX, SPK_1, SPK_2

### Your Speaker 3070 — Connector Note

Your speaker comes with a **white XP2.0mm 2-pin connector** and two wires:
- 🔴 Red wire = positive (+) → connects to DFPlayer `SPK_1`
- ⚫ Black wire = negative (−) → connects to DFPlayer `SPK_2`

> ⚠️ The white plastic connector cannot plug directly into a breadboard.
> You need to either:
> - **Option A (easiest):** Cut the white connector off, strip the wire ends, and push the bare wires into the breadboard holes
> - **Option B:** Buy a XP2.0mm to Dupont adapter (not necessary, Option A is fine)

---

## 🗂️ STEP 1 — Prepare Your SD Card (Do This First, On Your Laptop)

> ⚠️ Do this BEFORE touching any hardware.

### 1a — Format the SD card as FAT32
1. Insert microSD into your laptop (use adapter if needed)
2. Open **File Explorer** → right-click the SD card → **Format**
3. File System: **FAT32** → click **Start**

### 1b — Create folder and add MP3 files
1. Open the SD card
2. Create a new folder named exactly: `mp3` (lowercase, no spaces)
3. Put your azan MP3 files inside and rename them:

```
mp3/
  0001.mp3   ← Fajr azan
  0002.mp3   ← Normal azan (Dhuhr, Asr, Maghrib, Isha)
  0003.mp3   ← Ramadan variant (optional)
```

> ⚠️ Files MUST be named `0001.mp3`, `0002.mp3`, etc. Names like `fajr.mp3` will NOT work.

### 1c — Insert SD card into DFPlayer Mini
- Slot is on the TOP of the DFPlayer Mini board
- Push gently until it clicks
- Leave it in. Don't remove it.

---

## 🔌 STEP 2 — Place Components on Breadboard

> ⚠️ Do NOT plug in USB yet. Keep everything unpowered.

### 2a — Place the ESP32-S3
- Straddle it across the **center gap** of the breadboard
- Left pins go into left half, right pins go into right half
- USB-C ports hang off the bottom edge of the breadboard (that's fine)
- Push in gently and evenly

### 2b — Place the DFPlayer Mini
- Place it in empty rows **below** the ESP32-S3
- Also straddle the center gap
- Leave 3–4 empty rows between them for wire routing

```
Breadboard layout (top view):

  [+]══════════════════════════════════════
  [−]══════════════════════════════════════
  [         ESP32-S3 board                ]
  [         (pins on both sides)          ]
  [  (3-4 empty rows)                     ]
  [         DFPlayer Mini                 ]
  [         (pins on both sides)          ]
```

---

## ⚡ STEP 3 — Connect Power (Do This First)

> Always connect power wires before signal wires.

Connect these 4 wires:

| Wire # | From | To | Use colour |
|--------|------|----|------------|
| 1 | ESP32-S3 `3V3` pin | Breadboard `+` red rail | 🔴 Red |
| 2 | ESP32-S3 `GND` pin | Breadboard `−` black rail | ⚫ Black |
| 3 | DFPlayer `VCC` (pin 1, left side top) | Breadboard `+` red rail | 🔴 Red |
| 4 | DFPlayer `GND` (pin 7 or 16) | Breadboard `−` black rail | ⚫ Black |

> ⚠️ Use `3V3` pin on ESP32-S3, NOT the `5V` pin.
> Your board already has a built-in 5V→3.3V regulator. The DFPlayer runs fine on 3.3V and it keeps the signal voltages safe.

---

## 📡 STEP 4 — Connect Communication Wires (TX / RX)

### 4a — TX wire from ESP32 to DFPlayer (needs the resistor)

The 1kΩ resistor goes IN BETWEEN. Here's how to do it on the breadboard:

1. Find a free empty row on the breadboard (away from your components)
2. Push one leg of the resistor into that row
3. Push the other leg into the next row over (they must be in different rows)

```
Breadboard rows:
  Row 20: [resistor leg 1] ← wire from ESP32-S3 TX goes here
  Row 21: [resistor leg 2] ← wire to DFPlayer RX goes here
```

4. Connect:
   - Wire: ESP32-S3 `TX` pin → row 20 (same row as resistor leg 1)
   - Wire: row 21 (resistor leg 2) → DFPlayer `RX` pin (pin 2, left side)

```
ESP32-S3 TX ──[wire]──[1kΩ resistor]──[wire]── DFPlayer RX
```

> ⚠️ Why the resistor? The ESP32 outputs 3.3V. The resistor limits current to protect the DFPlayer RX pin from damage over time.

### 4b — RX wire from DFPlayer to ESP32 (direct, no resistor)

Simple direct wire:
- Wire: DFPlayer `TX` (pin 3, left side) → ESP32-S3 `RX` pin

```
DFPlayer TX ──[wire]── ESP32-S3 RX
```

> 💡 Always remember: TX → RX, RX → TX. They always cross.

---

## 🔊 STEP 5 — Connect the Speaker

Your speaker has a white XP2.0mm connector. You need to cut it off first.

### 5a — Prepare the speaker wires
1. Cut the white plastic connector off (cut close to the connector, keep the wire long)
2. Strip about 5mm of insulation off each wire end
3. Twist the bare copper strands tightly so they don't fray

### 5b — Connect to DFPlayer
Push the bare wire ends directly into the breadboard holes next to the DFPlayer pins:

| Speaker wire | Connect to |
|-------------|------------|
| 🔴 Red wire | DFPlayer `SPK_1` (pin 6 left side, or pin 15 right side — either works) |
| ⚫ Black wire | DFPlayer `SPK_2` (pin 8 left side, or pin 13 right side — either works) |

> ⚠️ Do NOT connect speaker wires to the power rails. They go to SPK_1 and SPK_2 only.

---

## ✅ STEP 6 — Full Checklist Before Powering On

Go through every item. Don't skip.

- [ ] SD card inserted into DFPlayer Mini (slot on top, clicked in)
- [ ] ESP32-S3 `3V3` → breadboard `+` red rail
- [ ] ESP32-S3 `GND` → breadboard `−` black rail
- [ ] DFPlayer `VCC` → breadboard `+` red rail
- [ ] DFPlayer `GND` → breadboard `−` black rail
- [ ] ESP32-S3 `TX` → 1kΩ resistor → DFPlayer `RX`
- [ ] DFPlayer `TX` → ESP32-S3 `RX` (direct wire, no resistor)
- [ ] Speaker 🔴 red → DFPlayer `SPK_1`
- [ ] Speaker ⚫ black → DFPlayer `SPK_2`
- [ ] No wires touching each other accidentally
- [ ] All components sitting flat and fully inserted into breadboard

---

## 🗺️ Full Wiring Diagram

```
                        BREADBOARD
  [+] red rail  ══════════════════════════════════
  [−] black rail══════════════════════════════════
         │                              │
  ESP32-S3 (Robotronik)          DFPlayer Mini
  ─────────────────              ─────────────
  3V3  ──────────────────────►  VCC  (pin 1)
  GND  ──────────────────────►  GND  (pin 7 or 16)
  TX   ──[1kΩ resistor]──────►  RX   (pin 2)
  RX   ◄─────────────────────── TX   (pin 3)

                                SPK_1 (pin 6 or 15) ────► Speaker 🔴 red
                                SPK_2 (pin 8 or 13) ────► Speaker ⚫ black
```

---

## 🔥 STEP 7 — Smoke Test (First Power On)

> Go slow. Watch carefully.

1. Use the **RIGHT USB-C port** on your ESP32-S3 (the one labelled CH343P / USB to Serial)
2. Plug into your laptop or USB charger
3. Watch for 5 seconds:

| What you see | Meaning |
|-------------|---------|
| ✅ ESP32-S3 power LED turns on | Board has power — good |
| ✅ DFPlayer Mini LED blinks once | DFPlayer has power — good |
| ✅ Nothing gets hot | Wiring is correct — good |
| ❌ Burning smell | Unplug immediately, recheck wiring |
| ❌ Any component hot to touch | Unplug immediately, recheck wiring |
| ❌ DFPlayer LED does not blink | Check VCC and GND connections |

If all ✅ — **hardware is ready!** 🎉

---

## 💻 STEP 8 — Software (We Do This Together Later)

Hardware is done. Now we write code and upload it to the ESP32-S3.

---

### How it works — plain English

```
First boot (or when schedule is missing/expired):

  1. Try to connect to your Wi-Fi
     → Can't connect? Opens a hotspot called "AzanClock"
     → Connect your phone to it → a page opens → enter your Wi-Fi password
     → Saves password, connects, never asks again

  2. Sync time from internet (NTP)
     → Gets exact Malaysia time — no clock chip needed

  3. Fetch full year prayer schedule from API (ONE TIME per year)
     → Downloads all 365 days of prayer times in one go
     → Saves it to the ESP32's internal storage (LittleFS)
     → Next year it fetches again automatically

  4. Calculate exactly how many seconds until the next prayer
     → Sets a precise countdown timer
     → ESP32 does NOTHING until that timer fires
     → No checking every minute — timer wakes it up at the exact second

  5. Timer fires → plays the correct azan → sets timer for the NEXT prayer
     → Fajr → plays 0001.mp3
     → Dhuhr / Asr / Maghrib / Isha → plays 0002.mp3
     → Ramadan mode → plays 0003.mp3

  6. Web page on your phone (always available on your Wi-Fi):
     → Change volume
     → Change city
     → Force re-fetch schedule
     → Update firmware wirelessly (OTA)
```

---

### Why this is better than checking every minute

| Every-minute polling (old way) | One-shot timer (our way) |
|-------------------------------|-------------------------|
| Wakes up 1,440 times per day | Wakes up exactly 5 times per day |
| Wastes CPU and power | CPU sleeps between azans |
| Can miss a prayer by up to 60s | Fires at the exact second |
| Needs Wi-Fi every day | Wi-Fi only needed once per year |

---

### Where data is stored

Your ESP32-S3 (N16R8) has **16MB of flash memory** built in. We use a small part of it called **LittleFS** — think of it like a tiny hard drive inside the chip.

```
LittleFS (internal flash):
  /prayer_schedule.json   ← full year of prayer times (~9KB)
  /config.json            ← your city, volume setting, etc.
```

The SD card is only used for MP3 audio files. The schedule never touches the SD card.

---

### Prayer schedule storage size

```
365 days × 5 prayers × "HH:MM" = about 9KB
Your flash has 16,000KB available
Usage = 0.06% of available space ✅
```

---

### API used to fetch prayer times

```
GET https://api.aladhan.com/v1/calendar/{year}?latitude=3.1390&longitude=101.6869&method=11
```

- Free, no account needed
- `method=11` = JAKIM (Malaysia standard)
- Returns all 12 months in one response
- Called once per year only
- If Wi-Fi is down at boot, it uses last saved schedule from flash

---

### Arduino libraries we will install

| Library | What it does |
|---------|-------------|
| `LittleFS` | Built-in — saves schedule to flash |
| `DFRobotDFPlayerMini` | Talks to the DFPlayer, controls volume and play |
| `WiFiManager` | Handles the Wi-Fi setup hotspot |
| `ESPAsyncWebServer` | Serves the settings web page on your phone |
| `ArduinoJson` | Reads the prayer time API response |
| `ArduinoOTA` | Wireless firmware updates |

---

### Which USB-C port to use for uploading code

> Use the **RIGHT port** (labelled CH343P / USB to Serial) — this talks to your laptop for code upload.
> The left port is for USB-OTG only.

---

## 🔜 What To Do Next

1. 🛒 Buy all components from the list at the top
2. 💾 Prepare SD card with MP3 files (Step 1)
3. ✂️ Cut the white connector off the speaker wires (Step 5a)
4. 🔌 Wire everything (Steps 2–5)
5. ✅ Run the smoke test (Step 7)
6. 💬 Come back and say **"hardware done"** → we start the software together

---

> 📌 Tip: Take a photo of your breadboard after each wiring step.
> If something goes wrong, you can look back at the photos to find the mistake.
