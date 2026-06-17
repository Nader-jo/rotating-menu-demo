#pragma once

#include <Arduino.h>
#include <Arduino_GFX_Library.h>

// ============================================================================
//  Hardware Pin Assignments — Waveshare ESP32-S3 Touch LCD 1.47"
// ============================================================================

// Display SPI
#define PIN_LCD_CS      21
#define PIN_LCD_DC      45
#define PIN_LCD_RST     47
#define PIN_LCD_SCK     38
#define PIN_LCD_MOSI    39
#define PIN_LCD_BL      46
#define PIN_LCD_HW_RST  40

// Touch I2C (AXS5106L)
#define PIN_TOUCH_SDA   42
#define PIN_TOUCH_SCL   41
#define PIN_TOUCH_RST   47
#define PIN_TOUCH_INT   48

// ============================================================================
//  Display Geometry
// ============================================================================

#define SCREEN_W  172
#define SCREEN_H  320
#define ROTATION  0   // 0=portrait, 1=landscape, 2=portrait-flip, 3=landscape-flip

// ============================================================================
//  Wheel Geometry
//
//  Items are placed at equal angular intervals around a vertical wheel.
//  sin(angle) drives Y position, cos(angle) drives depth.
//  An off-axis camera shifts rear cards horizontally.
// ============================================================================

static constexpr float MIN_SCALE = 0.10f;   // Smallest card scale (rear)
static constexpr float MAX_SCALE = 1.00f;   // Largest card scale (front)

static constexpr float BASE_CARD_W = SCREEN_W * 0.60f;  // Card width at scale 1
static constexpr float BASE_CARD_H = SCREEN_H * 0.60f;  // Card height at scale 1

static constexpr float WHEEL_RADIUS_Y = SCREEN_H * 0.35f;  // Vertical spread of the wheel
static constexpr float WHEEL_CENTER_X = SCREEN_W * 0.40f;  // Horizontal center (offset left for off-axis feel)
static constexpr float HORIZONTAL_DEPTH_RANGE = SCREEN_W * 0.50f;  // How much rear cards shift horizontally

static constexpr float REAR_VISIBILITY_LIMIT = -0.9f;  // Cards behind this depth are hidden

// ============================================================================
//  Interaction Tuning
// ============================================================================

// Pixels of finger movement to rotate one menu item
static constexpr float SWIPE_PIXELS_PER_ITEM = SCREEN_H * 0.45f;

// Inertia
static constexpr float FRICTION = 2.2f;                 // Exponential decay rate
static constexpr float MIN_INERTIA_VELOCITY = 0.65f;    // Minimum velocity to enter inertia

// Snap-to-front
static constexpr float SNAP_VELOCITY_THRESHOLD = 0.35f;  // Velocity below which snapping starts
static constexpr float SNAP_STIFFNESS = 100.0f;           // Spring stiffness
static constexpr float SNAP_DAMPING = 20.0f;              // Spring damping (near 2*sqrt(stiffness))

// ============================================================================
//  Menu Items
// ============================================================================

#define ITEM_COUNT 6

struct MenuItem
{
    uint16_t color;
    uint16_t textColor;
    const char *label;
};

static const MenuItem ITEMS[ITEM_COUNT] =
{
    {RGB565( 30, 100, 230), RGB565_WHITE, "MUSIC"},
    {RGB565(240, 120,  30), RGB565_WHITE, "TIMER"},
    {RGB565(230, 200,  40), RGB565_WHITE, "WEATHER"},
    {RGB565(130,  70, 220), RGB565_WHITE, "PHOTOS"},
    {RGB565(220,  60,  70), RGB565_WHITE, "SETTINGS"},
    {RGB565(  0, 170, 170), RGB565_WHITE, "ALBUMS"}
};

// ============================================================================
//  Rendering
// ============================================================================

#define BACKGROUND_COLOR RGB565(0, 0, 0)
