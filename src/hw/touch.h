#pragma once

#include <Arduino.h>
#include <Wire.h>
#include "config.h"

// Initializes the AXS5106L touch controller over I2C.
void touchInit();

// Reads the current touch state. Returns true if a finger is down.
// Outputs the touch coordinates via the referenced x, y parameters.
bool touchRead(int &x, int &y);
