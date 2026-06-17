#pragma once

#include <Arduino_GFX_Library.h>
#include "types.h"

// Initialize the off-screen canvas. Must be called after the display is ready.
void rendererInit(Arduino_GFX *display);

// Render one frame: clear, project all items, sort, draw, push to display.
void rendererFrame(const WheelRuntime &rt);
