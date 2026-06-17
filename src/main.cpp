/*
 * Rotating Wheel Menu Demo
 * ESP32-S3 Touch LCD 1.47" (172x320, ST7789/JD9853)
 *
 * Colored rounded-rect menu items orbit on a vertical wheel.
 * Vertical swipes rotate the wheel with inertia and snap-to-front.
 * An off-axis camera shifts rear cards horizontally for depth.
 *
 * Touch:    AXS5106L over I2C
 * Display:  Arduino_GFX + Arduino_Canvas (flicker-free double buffer)
 */

#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include "esp_lcd_touch_axs5106l.h"
#include "config.h"
#include "display.h"
#include "touch.h"
#include "wheel.h"
#include "renderer.h"

// ============================================================================
//  Globals
// ============================================================================

static Arduino_DataBus *bus = createDisplayBus();
static Arduino_GFX     *gfx = createDisplay(bus);
static WheelRuntime     wheelRt;

// ============================================================================
//  Touch → Wheel bridge
// ============================================================================

static bool wasTouchDown = false;

static void pollTouch()
{
    int x, y;
    bool down = touchRead(x, y);
    uint32_t now = millis();

    if (down && !wasTouchDown)
        wheelOnTouchDown(wheelRt, x, y, now);
    else if (down && wasTouchDown)
        wheelOnTouchMove(wheelRt, x, y, now);
    else if (!down && wasTouchDown)
        wheelOnTouchUp(wheelRt);

    wasTouchDown = down;
}

// ============================================================================
//  Arduino Entry Points
// ============================================================================

void setup()
{
    Serial.begin(115200);
    Serial.println("Rotating Menu Demo — ESP32-S3 Touch LCD 1.47");

    // Hardware reset
    pinMode(PIN_LCD_HW_RST, OUTPUT);
    digitalWrite(PIN_LCD_HW_RST, 0);
    delay(10);
    digitalWrite(PIN_LCD_HW_RST, 1);

    // Display
    gfx->begin();
    lcdRegisterInit(bus);
    gfx->setRotation(ROTATION);
    gfx->fillScreen(RGB565_BLACK);
    pinMode(PIN_LCD_BL, OUTPUT);
    digitalWrite(PIN_LCD_BL, HIGH);

    // Touch
    touchInit();

    // Wheel + renderer
    rendererInit(gfx);
    wheelInit(wheelRt);
}

void loop()
{
    pollTouch();
    wheelUpdate(wheelRt);
    rendererFrame(wheelRt);
}
