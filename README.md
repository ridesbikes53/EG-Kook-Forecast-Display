# EG Kook Forecast Display

A live surf forecast for the Half Moon Bay area on a small touchscreen, built from an
inexpensive ESP32 display board. It shows swell height, period and direction, wind, tide,
a plain-English summary for beginners, and an hour-by-hour color timeline so you can
see at a glance when to paddle out.

Spots included: **Princeton Jetty**, **Mavericks**, **Montara**, **Miramar**.
Swipe left or right on the screen to switch.

> Forecasts are a guide, not a guarantee. Always look at the water yourself.
> Mavericks is for experts only; the display rates conditions, not your ability.

## What you need

- A **4.0" ESP32-32E display module** (ST7796S screen, XPT2046 resistive touch, 320x480).
  LCDWiki calls it the E32R40T: https://www.lcdwiki.com/4.0inch_ESP32-32E_Display
- A USB-C data cable and any 5V phone charger.
- A computer with [VS Code](https://code.visualstudio.com/) and the
  [PlatformIO](https://platformio.org/) extension.

Other boards will need different pins. The display and touch pins are in `src/main.cpp`.

## Build and flash

1. Clone or download this repo and open the folder in VS Code.
2. Plug in the board and click **Upload** (the arrow in the PlatformIO toolbar).
3. The first build downloads the libraries (LovyanGFX, ArduinoJson, WiFiManager).

If the screen stays black, try a different backlight pin in `src/main.cpp`. A first
check that only tests the screen is in `examples/hwtest_main.cpp` (copy it over
`src/main.cpp` to use it).

## First-time setup (no code changes needed)

1. Power it on. The screen says "Wi-Fi setup".
2. On your phone, join the Wi-Fi network **SurfDisplay-Setup**.
3. A setup page opens (or browse to `192.168.4.1`). Pick your home Wi-Fi and save.
4. Wait about 30 seconds. The forecast appears and refreshes every 10 minutes.

## Using it

- **Swipe left or right** to change spots. The last spot is remembered.
- **Touch and hold the screen for 8 seconds** (keep your finger still) to forget the
  Wi-Fi network and return to setup.
- The BOOT button also works: tap for the next spot, hold 3 seconds to forget Wi-Fi.
- The backlight dims from 9 PM to 6 AM.

## Making it your own

| File | What to change |
|---|---|
| `src/spots.h` | Add or edit spots: coordinates, how big is "good", which wind direction counts as offshore |
| `src/scoring.h` | The rating rules, the summary sentences, how the best window is picked |
| `src/config.h` | Tide station, buoy, time zone, refresh rate, dimming hours, swipe sensitivity |
| `src/main.cpp` | Data fetching and the screen layout |

Tips:

- To add a spot, copy an entry in `spots.h` and change the numbers. The page dots update
  automatically.
- If swiping goes the wrong way, set `SWIPE_INVERT` to 1 in `config.h`. If touch axes
  are swapped, try `TOUCH_OFFSET_ROT` 1 to 7.
- The rating weights and thresholds are rough guesses. Tuning them against what you
  actually surf is the best improvement you can make.
- `scoring.h` has no Arduino code in it, so you can compile and test it on a computer.

## Where the data comes from

- Waves: [Open-Meteo Marine API](https://open-meteo.com/en/docs/marine-weather-api)
- Wind and sunrise/sunset: [Open-Meteo Forecast API](https://open-meteo.com/)
- Tides: NOAA CO-OPS tide predictions (station set in `config.h`)
- Buoy readings: NOAA NDBC (buoy set in `config.h`)

No API keys are needed. Check Open-Meteo's terms before using any of this commercially.

## Known limitations

- The wave model grid is coarse, so spots a few miles apart get nearly the same swell
  numbers. What differs per spot is wind, the offshore direction and the size thresholds.
- Wave models describe open water, not how a specific reef or beach reshapes the swell.
  Nearshore sources such as [CDIP](https://cdip.ucsd.edu/) could improve this.
- Local wind is often the weakest part of any forecast.
- Offshore directions and size thresholds in `spots.h` are estimates.

## License

MIT. See `LICENSE`. Have fun, and send improvements back.
