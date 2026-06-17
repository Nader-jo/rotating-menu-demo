# Rotating Wheel Menu Demo

A touchscreen rotating wheel menu for the [Waveshare ESP32-S3 Touch LCD 1.47"](https://www.waveshare.com/esp32-s3-touch-lcd-1.47.htm) (172x320, ST7789/JD9853). Colored rounded-rect cards orbit on a vertical wheel with inertia, snap-to-front, and an off-axis camera perspective.

![Board](resources/ESP32-S3-Touch-LCD-1.47-details-1.jpg)

## Features

- Vertical wheel rotation driven by touch swipe
- Exponential inertia with configurable friction
- Critically damped spring snap-to-front
- Off-axis camera shifts rear cards horizontally for depth
- Depth-sorted rendering (rear drawn first)
- Rounded rectangle cards with drop shadows
- Depth-based shading (rear cards darken)
- Flicker-free rendering via off-screen `Arduino_Canvas`
- All geometry derived from `SCREEN_W` / `SCREEN_H` — portable to other displays

## Hardware

| Component | Detail |
|---|---|
| Board | Waveshare ESP32-S3 Touch LCD 1.47" |
| Display | 172x320 ST7789/JD9853, SPI |
| Touch | AXS5106L capacitive, I2C |
| MCU | ESP32-S3, 240MHz, 320KB RAM, 8MB Flash |

## Project Structure

```
rotating-menu-demo/
├── platformio.ini                PlatformIO build config
├── README.md
├── lib/
│   └── esp_lcd_touch_axs5106l/   AXS5106L touch driver
└── src/
    ├── main.cpp                  Entry point — setup, loop, touch bridge
    ├── config/                   Hardware pins, geometry, tuning, menu items
    │   └── config.h
    ├── hw/                       Display + touch hardware drivers
    │   ├── display.h/.cpp        SPI bus creation, ST7789 + JD9853 panel init
    │   └── touch.h/.cpp          AXS5106L touch controller wrapper
    ├── wheel/                    Rotating wheel engine
    │   ├── types.h               WheelState, WheelRuntime, ProjectedCard
    │   └── wheel.h/.cpp          Projection, physics, snap-to-front, touch
    └── render/                   Off-screen canvas drawing
        └── renderer.h/.cpp       Card rendering, drop shadows, depth sort
```

Include directories (`src/config`, `src/hw`, `src/wheel`, `src/render`) are set in `platformio.ini` so cross-folder `#include "filename.h"` works without path prefixes.

## Build & Flash

### Prerequisites

- [PlatformIO](https://platformio.org/) (VS Code extension or CLI)
- USB-C cable connected to the ESP32-S3

### Build

```bash
cd rotating-menu-demo
pio run
```

### Flash

```bash
pio run --target upload
```

### Monitor Serial Output

```bash
pio device monitor
```

## Configuration

All tuning lives in `src/config/config.h`. Key groups:

### Display

| Define | Default | Description |
|---|---|---|
| `SCREEN_W` | 172 | Display width in pixels |
| `SCREEN_H` | 320 | Display height in pixels |
| `ROTATION` | 0 | 0=portrait, 1=landscape, 2=flip, 3=landscape-flip |

### Wheel Geometry

| Constant | Default | Description |
|---|---|---|
| `WHEEL_RADIUS_Y` | `SCREEN_H * 0.35` | Vertical spread of the wheel arc |
| `WHEEL_CENTER_X` | `SCREEN_W * 0.40` | Horizontal center of the wheel |
| `HORIZONTAL_DEPTH_RANGE` | `SCREEN_W * 0.50` | How far rear cards shift horizontally (off-axis effect) |
| `BASE_CARD_W` | `SCREEN_W * 0.60` | Card width at full scale |
| `BASE_CARD_H` | `SCREEN_H * 0.60` | Card height at full scale |
| `MIN_SCALE` | 0.10 | Smallest card scale (rear) |
| `MAX_SCALE` | 1.00 | Largest card scale (front) |

### Interaction

| Constant | Default | Description |
|---|---|---|
| `SWIPE_PIXELS_PER_ITEM` | `SCREEN_H * 0.45` | Pixels of finger movement per menu item |
| `FRICTION` | 2.2 | Inertia decay rate (higher = stops faster) |
| `SNAP_STIFFNESS` | 100.0 | Snap spring stiffness |
| `SNAP_DAMPING` | 20.0 | Snap spring damping |

### Menu Items

Edit the `ITEMS[]` array in `src/config/config.h`:

```cpp
static const MenuItem ITEMS[] =
{
    {RGB565( 30, 100, 230), RGB565_WHITE, "MUSIC"},
    {RGB565(240, 120,  30), RGB565_WHITE, "TIMER"},
    // ... add more items here
};
```

Each item needs an RGB565 color and text color. Labels are defined but not rendered in the current version.

## How It Works

![How the rotating wheel works](resources/infographic.png)

### Projection

Each menu item is placed at equal angular intervals around a vertical wheel:

```
angle = rotation + index * (2π / itemCount)
y     = screenCenterY + sin(angle) * radius
depth = cos(angle)     // +1 = front, -1 = rear
```

Cards are scaled by a quadratic depth curve (`depth01²`) to emphasize the front card. The off-axis camera shifts rear cards horizontally:

```
x = wheelCenterX + (1 - visualDepth) * horizontalDepthRange
```

### Touch → Rotation

Vertical finger movement (`dy`) is converted to radians:

```
radiansPerPixel = angleStep / swipePixelsPerItem
rotation += dy * radiansPerPixel
```

### Physics

1. **Tracking**: Direct finger-to-wheel mapping with velocity filtering
2. **Inertia**: `angularVelocity *= exp(-friction * dt)` — frame-rate independent
3. **Snapping**: Critically damped spring: `accel = stiffness * error - damping * velocity`

## Adapting to Other Displays

1. Change `SCREEN_W`, `SCREEN_H`, and `ROTATION` in `src/config/config.h`
2. Adjust `WHEEL_RADIUS_Y`, `WHEEL_CENTER_X`, `HORIZONTAL_DEPTH_RANGE` to taste
3. Update the LCD init sequence in `src/hw/display.cpp` if using a different panel
4. Update pin definitions for your board

## License

This project is provided as-is for educational purposes. Use freely in your own projects.
