#pragma once

#include <Arduino_GFX_Library.h>
#include "config.h"

// Creates the SPI data bus for the ST7789 display.
Arduino_DataBus *createDisplayBus();

// Creates the ST7789 GFX object with correct offsets for the 172x320 panel.
Arduino_GFX *createDisplay(Arduino_DataBus *bus);

// Sends the JD9853 panel register init sequence (Waveshare 1.47" specific).
void lcdRegisterInit(Arduino_DataBus *bus);
