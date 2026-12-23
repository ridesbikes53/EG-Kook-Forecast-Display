// Step 1: hardware test. Proves the screen, backlight, colors and rotation work.
// Pins below match LCDWiki's pin table for the E32R40T/E32N40T:
// https://www.lcdwiki.com/4.0inch_ESP32-32E_Display

#include <Arduino.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7796 _panel;
  lgfx::Bus_SPI _bus;
  lgfx::Light_PWM _light;

 public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read = 16000000;
      cfg.pin_sclk = 14;
      cfg.pin_mosi = 13;
      cfg.pin_miso = 12;
      cfg.pin_dc = 2;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs = 15;
      cfg.pin_rst = -1;  // tied to ESP32 reset (EN)
      cfg.pin_busy = -1;
      cfg.panel_width = 320;
      cfg.panel_height = 480;
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.readable = true;
      cfg.invert = false;    // flip to true if colors look inverted
      cfg.rgb_order = false; // flip to true if red and blue are swapped
      cfg.bus_shared = true; // touch controller shares this SPI bus
      _panel.config(cfg);
    }
    {
      auto cfg = _light.config();
      cfg.pin_bl = 27;       // backlight; try 21 if screen stays dark
      cfg.invert = false;
      cfg.freq = 44100;
      cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
    setPanel(&_panel);
  }
};

LGFX tft;

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);  // landscape, 480x320. Try 3 if upside down.
  tft.setBrightness(200);
  Serial.printf("Screen: %d x %d\n", tft.width(), tft.height());

  tft.fillScreen(tft.color565(12, 46, 63));  // ocean background

  // Rating colors, left to right: Poor, Fair, Good, Great
  uint16_t colors[4] = {
      tft.color565(228, 87, 46), tft.color565(242, 184, 75),
      tft.color565(111, 208, 140), tft.color565(76, 201, 240)};
  for (int i = 0; i < 4; i++) {
    tft.fillRoundRect(20 + i * 110, 110, 100, 60, 8, colors[i]);
  }

  tft.setTextColor(tft.color565(244, 238, 223));
  tft.setFont(&fonts::FreeSansBold18pt7b);
  tft.setCursor(20, 40);
  tft.print("Princeton Jetty");
  tft.setFont(&fonts::FreeSans12pt7b);
  tft.setCursor(20, 220);
  tft.printf("%d x %d - hardware OK", tft.width(), tft.height());
}

void loop() {}
