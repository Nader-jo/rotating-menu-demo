#pragma once

#include "types.h"

// Derived constants
static constexpr float WHEEL_TWO_PI      = 6.28318530718f;
static constexpr float ANGLE_STEP        = WHEEL_TWO_PI / ITEM_COUNT;
static constexpr float RADIANS_PER_PIXEL = ANGLE_STEP / SWIPE_PIXELS_PER_ITEM;

// Initialize wheel runtime to default state.
void wheelInit(WheelRuntime &rt);

// Touch event handlers — call these from your touch polling code.
void wheelOnTouchDown(WheelRuntime &rt, int x, int y, uint32_t nowMs);
void wheelOnTouchMove(WheelRuntime &rt, int x, int y, uint32_t nowMs);
void wheelOnTouchUp(WheelRuntime &rt);

// Advance the wheel simulation. Call once per frame.
void wheelUpdate(WheelRuntime &rt);

// Project a single menu item into screen-space coordinates.
ProjectedCard wheelProject(const WheelRuntime &rt, int index);

// Sort an array of projected cards by depth (rear to front).
void wheelSortByDepth(ProjectedCard *cards, int count);

// Shade an RGB565 color by a brightness factor [0, 1].
uint16_t shade565(uint16_t color, float factor);
