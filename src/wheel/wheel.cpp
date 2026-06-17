#include "wheel.h"
#include <math.h>

// ============================================================================
//  Helpers
// ============================================================================

static float clampf(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static float wrapAngle(float a)
{
    a = fmodf(a, WHEEL_TWO_PI);
    if (a < 0.0f)
        a += WHEEL_TWO_PI;
    return a;
}

uint16_t shade565(uint16_t c, float f)
{
    f = clampf(f, 0.0f, 1.0f);
    uint16_t r = (uint16_t)(((c >> 11) & 0x1F) * f);
    uint16_t g = (uint16_t)(((c >> 5)  & 0x3F) * f);
    uint16_t b = (uint16_t)((c & 0x1F) * f);
    return (r << 11) | (g << 5) | b;
}

// ============================================================================
//  Init
// ============================================================================

void wheelInit(WheelRuntime &rt)
{
    rt = WheelRuntime{};
    rt.lastFrameTimeMs = millis();
}

// ============================================================================
//  Touch Handling
// ============================================================================

// Forward declaration
void wheelBeginSnap(WheelRuntime &rt);

void wheelOnTouchDown(WheelRuntime &rt, int x, int y, uint32_t nowMs)
{
    rt.state = WheelState::Tracking;
    rt.angularVelocity = 0.0f;
    rt.filteredVelocityY = 0.0f;
    rt.lastTouchX = x;
    rt.lastTouchY = y;
    rt.lastTouchTimeMs = nowMs;
}

void wheelOnTouchMove(WheelRuntime &rt, int x, int y, uint32_t nowMs)
{
    if (rt.state != WheelState::Tracking)
        return;

    // Vertical finger movement rotates the wheel
    float dy = y - rt.lastTouchY;
    rt.rotation += dy * RADIANS_PER_PIXEL;

    // Filter velocity for smooth inertia
    uint32_t dtMs = nowMs - rt.lastTouchTimeMs;
    dtMs = constrain(dtMs, (uint32_t)1, (uint32_t)50);
    float dt = dtMs / 1000.0f;
    float vy = (y - rt.lastTouchY) / dt;

    rt.filteredVelocityY = rt.filteredVelocityY * 0.70f + vy * 0.30f;
    rt.angularVelocity = rt.filteredVelocityY * RADIANS_PER_PIXEL;

    rt.lastTouchX = x;
    rt.lastTouchY = y;
    rt.lastTouchTimeMs = nowMs;
}

void wheelOnTouchUp(WheelRuntime &rt)
{
    if (rt.state != WheelState::Tracking)
        return;

    if (fabsf(rt.angularVelocity) > MIN_INERTIA_VELOCITY)
        rt.state = WheelState::Inertia;
    else
        wheelBeginSnap(rt);
}

// ============================================================================
//  Inertia — exponential friction, frame-rate independent
// ============================================================================

static void updateInertia(WheelRuntime &rt, float dt)
{
    rt.rotation += rt.angularVelocity * dt;
    rt.angularVelocity *= expf(-FRICTION * dt);

    if (fabsf(rt.angularVelocity) < SNAP_VELOCITY_THRESHOLD)
        wheelBeginSnap(rt);
}

// ============================================================================
//  Snap — critically damped spring toward nearest item
// ============================================================================

void wheelBeginSnap(WheelRuntime &rt)
{
    rt.snapTarget = roundf(rt.rotation / ANGLE_STEP) * ANGLE_STEP;
    rt.state = WheelState::Snapping;
}

static void updateSnap(WheelRuntime &rt, float dt)
{
    float error = rt.snapTarget - rt.rotation;
    float accel = SNAP_STIFFNESS * error - SNAP_DAMPING * rt.angularVelocity;

    rt.angularVelocity += accel * dt;
    rt.rotation += rt.angularVelocity * dt;

    // Converged — settle into Idle
    if (fabsf(error) < 0.0015f && fabsf(rt.angularVelocity) < 0.02f)
    {
        rt.rotation = rt.snapTarget;
        rt.angularVelocity = 0.0f;
        rt.state = WheelState::Idle;

        // Compute which item is now at the front
        int raw = (int)lroundf(-rt.rotation / ANGLE_STEP);
        rt.selectedIndex = ((raw % ITEM_COUNT) + ITEM_COUNT) % ITEM_COUNT;
    }
}

// ============================================================================
//  Frame Update
// ============================================================================

void wheelUpdate(WheelRuntime &rt)
{
    uint32_t now = millis();
    uint32_t dtMs = now - rt.lastFrameTimeMs;
    if (dtMs < 1) return;
    if (dtMs > 33) dtMs = 33;  // Clamp to ~30fps minimum to prevent jumps

    rt.lastFrameTimeMs = now;
    float dt = dtMs / 1000.0f;

    switch (rt.state)
    {
    case WheelState::Idle:
    case WheelState::Tracking:
        break;
    case WheelState::Inertia:
        updateInertia(rt, dt);
        break;
    case WheelState::Snapping:
        updateSnap(rt, dt);
        break;
    }
}

// ============================================================================
//  Projection — map one item from wheel-angle to screen-space rectangle
//
//  The wheel rotates on the Y-axis:
//    sin(angle) → vertical position on screen
//    cos(angle) → depth (front/back)
//
//  An off-axis camera shifts rear cards horizontally, creating a
//  perspective effect as if the viewer is slightly to one side.
// ============================================================================

ProjectedCard wheelProject(const WheelRuntime &rt, int index)
{
    ProjectedCard c{};

    float angle = wrapAngle(rt.rotation + index * ANGLE_STEP);

    float side  = sinf(angle);   // -1 left, +1 right (drives Y)
    float depth = cosf(angle);   // +1 front, -1 rear

    // Normalize depth to [0, 1] and apply quadratic curve for emphasis
    float depth01 = (depth + 1.0f) * 0.5f;
    float vd = depth01 * depth01;  // visual depth

    // Scale: front cards are full size, rear cards shrink
    float scale = MIN_SCALE + vd * (MAX_SCALE - MIN_SCALE);

    // Vertical position: items orbit up/down
    float yCenter = SCREEN_H * 0.5f + side * WHEEL_RADIUS_Y;

    // Horizontal position: rear cards shift right (off-axis camera)
    float xCenter = WHEEL_CENTER_X + (1.0f - vd) * HORIZONTAL_DEPTH_RANGE;

    // Cards compress vertically when viewed from the side
    float heightFacing = 0.45f + 0.55f * fabsf(depth);

    float w = BASE_CARD_W * scale;
    float h = BASE_CARD_H * scale * heightFacing;

    c.itemIndex = index;
    c.angle   = angle;
    c.depth   = depth;
    c.depth01 = depth01;
    c.visible = depth >= REAR_VISIBILITY_LIMIT;

    c.w = max(2, (int)lroundf(w));
    c.h = max(2, (int)lroundf(h));
    c.x = (int)lroundf(xCenter - c.w * 0.5f);
    c.y = (int)lroundf(yCenter - c.h * 0.5f);

    c.color = shade565(ITEMS[index].color, 0.38f + 0.62f * depth01);

    return c;
}

// ============================================================================
//  Depth Sort — insertion sort, fine for small arrays
// ============================================================================

void wheelSortByDepth(ProjectedCard *cards, int count)
{
    for (int i = 1; i < count; ++i)
    {
        ProjectedCard key = cards[i];
        int j = i - 1;
        while (j >= 0 && cards[j].depth > key.depth)
        {
            cards[j + 1] = cards[j];
            --j;
        }
        cards[j + 1] = key;
    }
}
