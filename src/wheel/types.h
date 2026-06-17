#pragma once

#include <Arduino.h>
#include "config.h"

// ============================================================================
//  Wheel State Machine
//
//  Idle     → no animation, waiting for touch
//  Tracking → finger is down, following drag
//  Inertia  → finger released, wheel decelerating with friction
//  Snapping → wheel settling onto the nearest item (damped spring)
// ============================================================================

enum class WheelState
{
    Idle,
    Tracking,
    Inertia,
    Snapping
};

// ============================================================================
//  Wheel Runtime — all mutable state for one wheel instance
// ============================================================================

struct WheelRuntime
{
    WheelState state = WheelState::Idle;

    float rotation        = 0.0f;   // Current wheel angle (radians)
    float angularVelocity = 0.0f;   // Current rotation speed (rad/s)
    float snapTarget      = 0.0f;   // Angle to snap toward

    float lastTouchX  = 0.0f;       // Previous touch position
    float lastTouchY  = 0.0f;
    float filteredVelocityY = 0.0f; // Low-pass filtered finger velocity

    uint32_t lastTouchTimeMs = 0;   // Timestamp of last touch sample
    uint32_t lastFrameTimeMs = 0;   // Timestamp of last frame

    int selectedIndex = 0;          // Index of the front-facing item
};

// ============================================================================
//  Projected Card — result of projecting one menu item onto screen space
// ============================================================================

struct ProjectedCard
{
    int itemIndex;

    float angle;      // Wrapped angle on the wheel
    float depth;      // cos(angle): +1 = front, -1 = rear
    float depth01;    // Normalized depth [0, 1]

    int x, y, w, h;  // Screen-space bounding rectangle

    uint16_t color;   // Shaded color based on depth
    bool visible;     // False if behind the camera
};
