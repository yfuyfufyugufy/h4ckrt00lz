// h4ckrt00lz OLED firmware
// Plays the spinning 3D mask intro on a 128x64 I2C OLED, then the h4ckrt00lz title, on loop.
//
// Board: Arduino UNO R4 Minima
// OLED:  1.3" SH1106 (default) or 0.96" SSD1306 - build with -DOLED_SSD1306 for the latter
// Wiring (I2C): VCC -> 5V, GND -> GND, SDA -> SDA (A4), SCL -> SCL (A5)
//
// Needs the U8g2 library. Frames come from tools/gen_frames.py.

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "frames.h"

#ifdef OLED_SSD1306
U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
#else
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
#endif

static void showFrame(uint8_t i) {
  oled.clearBuffer();
  oled.drawXBMP(0, 0, 128, 64, FRAMES[i]);
  oled.sendBuffer();
}

static void showTitle(bool on) {
  oled.clearBuffer();
  if (on) {
    oled.setFont(u8g2_font_courB14_tr);
    const char *t = "h4ckrt00lz";
    oled.drawStr((128 - oled.getStrWidth(t)) / 2, 38, t);
  }
  oled.sendBuffer();
}

void setup() {
  Wire.setClock(400000);
  oled.begin();
  oled.setContrast(255);
}

void loop() {
  // 1. mask spins and fades to black just before its back turns into view
  for (uint8_t i = 0; i < FRAME_COUNT; i++) {
    uint32_t t = millis();
    showFrame(i);
    while (millis() - t < FRAME_MS) {}
  }
  // 2. hold black
  showTitle(false);
  delay(1200);
  // 3. title with a little flicker
  showTitle(true);  delay(1800);
  showTitle(false); delay(70);
  showTitle(true);  delay(120);
  showTitle(false); delay(50);
  showTitle(true);  delay(2200);
  showTitle(false); delay(800);
}
