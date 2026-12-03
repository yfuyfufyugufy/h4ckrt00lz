# h4ckrt00lz OLED firmware

Plays the spinning 3D mask intro on a 128x64 I2C OLED, then the h4ckrt00lz title, on loop.

- **Board:** Arduino UNO R4 Minima
- **OLED:** 1.3" SH1106 (default) or 0.96" SSD1306 (build with `-DOLED_SSD1306`)
- **Wiring:** VCC → 5V, GND → GND, SDA → SDA (A4), SCL → SCL (A5)

Easiest way to install: open `install.html` on the site in Chrome/Edge and press **INSTALL FIRMWARE**.

The `.bin` files are built by GitHub Actions (`.github/workflows/firmware.yml`) and published with the site.
To regenerate the animation frames: `python3 tools/gen_frames.py` (needs numpy + Pillow). `preview.png` shows every frame.
