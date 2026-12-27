# M5PaperWeather

Modified version of M5PaperWeather: https://github.com/Bastelschlumpf/M5PaperWeather
You can create your own icons with [LCD Image Converter](https://github.com/riuson/lcd-image-converter) 

## Features:

* Local weather forecast
* Astronauts currently in space 
* Coraona virus incidence
* Travel time e.g. to your work

## Getting Started

Build with platform.io.
You need to rename `ConfigTemplate.h` to `Config.h` and put your own infos in there.

## Add new Icons

Use cd-image-converter, choose a 64x64 image and convert it to C-Source-Code:

Settings:
* Options -> Conversion... -> Preset: Color R5G6B5
* Options -> Image -> Block size: 8 bit

Astronaut from https://www.flaticon.com/free-icon/astronaut_500379
Wind from https://github.com/erikflowers/weather-icons/

### Alternative: free SVG icons (used for the car icons CAR*42x42)

The car icons in `src/Icons.h` were generated from Material Design Icons
(MIT License, (c) Pictogrammers, https://pictogrammers.com) via the Iconify API:

```bash
# 1. download SVG (black on transparent), e.g. https://api.iconify.design/mdi/battery-outline.svg?height=64&color=%23000000
# 2. render to PNG 42x42 with cairosvg, composite on white, convert to 4-bit gray with Pillow
# 3. emit a C array: static const uint8_t NAME42x42[42*42*2] = { ... };
```

Icon data format (read by `WeatherDisplay::DrawIcon` in `src/Display.h`):

* `uint8_t` array with 2 bytes per pixel, little-endian `uint16_t`
* high nibble of the uint16 = brightness (15 = white, 0 = black)
* `DrawIcon` maps it to the e-paper gray level via `15 - (pixel / 4096)`
* array size = width * height * 2 bytes, stride in `DrawIcon` = width (pass dx/dy)

## Tests

### Run with PlatformIO (recommended in VS Code)

```bash
pio test -e native
```

Each subdirectory of `test/` is a separate test program (own `main()`).

### Run with script (no PlatformIO required)

```bash
./run_tests.sh
```

This compiles and runs all tests with `g++` directly.

### Run a single test manually

```bash
g++ -std=c++17 -D UNIT_TEST -I src -I test/test_utils_pure \
    test/test_utils_pure/test_utils_pure.cpp -o /tmp/test_utils && /tmp/test_utils
```

## Screen Shot

![ScreenShot](screenshot.jpeg)

