/*---------------------------------------------------------*\
| RGBController_SteelSeriesRival3Gen2.h                     |
|                                                           |
|   RGBController for SteelSeries Rival 3 Gen 2             |
|                                                           |
|   mresnick                                  24 Dec 2026   |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "SteelSeriesRival3Gen2Controller.h"

class RGBController_SteelSeriesRival3Gen2 : public RGBController
{
public:
    RGBController_SteelSeriesRival3Gen2(SteelSeriesRival3Gen2Controller* controller_ptr);
    ~RGBController_SteelSeriesRival3Gen2();

    void        SetupZones();

    void        DeviceUpdateLEDs();
    void        DeviceUpdateZoneLEDs(int zone);
    void        DeviceUpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    SteelSeriesRival3Gen2Controller*    controller;
};
