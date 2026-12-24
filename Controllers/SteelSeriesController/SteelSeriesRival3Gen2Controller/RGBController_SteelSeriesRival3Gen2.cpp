/*---------------------------------------------------------*\
| RGBController_SteelSeriesRival3Gen2.cpp                   |
|                                                           |
|   RGBController for SteelSeries Rival 3 Gen 2             |
|                                                           |
|   mresnick                                  24 Dec 2026   |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "RGBController_SteelSeriesRival3Gen2.h"

static const char* led_names[STEELSERIES_RIVAL_3_GEN_2_LED_COUNT] =
{
    "Front",
    "Middle",
    "Rear"
};

/**------------------------------------------------------------------*\
    @name SteelSeries Rival 3 Gen 2
    @category Mouse
    @type USB
    @save :x:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectSteelSeriesRival3Gen2
    @comment
\*-------------------------------------------------------------------*/

RGBController_SteelSeriesRival3Gen2::RGBController_SteelSeriesRival3Gen2(SteelSeriesRival3Gen2Controller* controller_ptr)
{
    controller              = controller_ptr;

    name                    = controller->GetNameString();
    vendor                  = "SteelSeries";
    type                    = DEVICE_TYPE_MOUSE;
    description             = "SteelSeries Rival 3 Gen 2 mouse";
    location                = controller->GetDeviceLocation();
    serial                  = controller->GetSerialString();

    mode Direct;
    Direct.name             = "Direct";
    Direct.value            = 0;
    Direct.flags            = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode       = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();
}

RGBController_SteelSeriesRival3Gen2::~RGBController_SteelSeriesRival3Gen2()
{
    Shutdown();

    delete controller;
}

void RGBController_SteelSeriesRival3Gen2::SetupZones()
{
    zone mouse_zone;
    mouse_zone.name         = "Mouse";
    mouse_zone.type         = ZONE_TYPE_LINEAR;
    mouse_zone.leds_min     = STEELSERIES_RIVAL_3_GEN_2_LED_COUNT;
    mouse_zone.leds_max     = STEELSERIES_RIVAL_3_GEN_2_LED_COUNT;
    mouse_zone.leds_count   = STEELSERIES_RIVAL_3_GEN_2_LED_COUNT;
    zones.push_back(mouse_zone);

    for(unsigned int led_idx = 0; led_idx < STEELSERIES_RIVAL_3_GEN_2_LED_COUNT; led_idx++)
    {
        led new_led;
        new_led.name        = led_names[led_idx];
        new_led.value       = led_idx;
        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_SteelSeriesRival3Gen2::DeviceUpdateLEDs()
{
    controller->SetColors(&colors[0]);
}

void RGBController_SteelSeriesRival3Gen2::DeviceUpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_SteelSeriesRival3Gen2::DeviceUpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_SteelSeriesRival3Gen2::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}
