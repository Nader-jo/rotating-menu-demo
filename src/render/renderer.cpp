#include "renderer.h"
#include "wheel.h"
#include "config.h"

static Arduino_Canvas *canvas = nullptr;
static Arduino_GFX    *gfx    = nullptr;

void rendererInit(Arduino_GFX *display)
{
    gfx = display;
    canvas = new Arduino_Canvas(SCREEN_W, SCREEN_H, gfx, 0, 0, 0);
    canvas->begin(GFX_SKIP_OUTPUT_BEGIN);
}

// ============================================================================
//  Card Drawing — rounded rect with drop shadow
// ============================================================================

static void drawCard(const ProjectedCard &c)
{
    int shadow = 1 + (int)(3.0f * c.depth01);
    int r = min(c.w, c.h) / 4;
    if (r < 2) r = 2;

    // Shadow
    canvas->fillRoundRect(c.x + shadow, c.y + shadow, c.w, c.h, r,
                          RGB565(20, 20, 25));
    // Card body
    canvas->fillRoundRect(c.x, c.y, c.w, c.h, r, c.color);

    // Label — centered on card
    /*const char *label = ITEMS[c.itemIndex].label;
    int len = strlen(label);
    if (len > 0)
    {
        // Pick text size that fits card width
        int textSize = 1;
        while (textSize < 4 && (len * 6 * (textSize + 1)) < c.w - 8)
            ++textSize;

        int charW = 6 * textSize;
        int charH = 8 * textSize;
        int textW = len * charW;

        canvas->setTextSize(textSize);
        canvas->setTextColor(ITEMS[c.itemIndex].textColor);
        canvas->setCursor(c.x + (c.w - textW) / 2,
                          c.y + (c.h - charH) / 2);
        canvas->print(label);
    }*/
}

// ============================================================================
//  Frame Render
// ============================================================================

void rendererFrame(const WheelRuntime &rt)
{
    canvas->fillScreen(BACKGROUND_COLOR);

    // Project all items and collect visible ones
    ProjectedCard visible[ITEM_COUNT];
    int count = 0;

    for (int i = 0; i < ITEM_COUNT; ++i)
    {
        ProjectedCard c = wheelProject(rt, i);
        if (c.visible)
            visible[count++] = c;
    }

    // Draw rear-to-front so nearest card overlaps others
    wheelSortByDepth(visible, count);
    for (int i = 0; i < count; ++i)
        drawCard(visible[i]);

    // Push the off-screen canvas to the display in one SPI transfer
    gfx->draw16bitRGBBitmap(0, 0,
                            (uint16_t *)canvas->getFramebuffer(),
                            SCREEN_W, SCREEN_H);
}
