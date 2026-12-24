/*---------------------------------------------------------*\
| SteelSeriesRival3Gen2Controller.h                         |
|                                                           |
|   Driver for SteelSeries Rival 3 Gen 2                    |
|                                                           |
|   mresnick                                  24 Dec 2026   |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>
#include "RGBController.h"

#define STEELSERIES_RIVAL_3_GEN_2_LED_COUNT         3
#define STEELSERIES_RIVAL_3_GEN_2_PACKET_SIZE       65
#define STEELSERIES_RIVAL_3_GEN_2_CMD_COLORS        0x21
#define STEELSERIES_RIVAL_3_GEN_2_ALL_ZONES         0x07
#define STEELSERIES_RIVAL_3_GEN_2_REPLY_TIMEOUT_MS  50

class SteelSeriesRival3Gen2Controller
{
public:
    SteelSeriesRival3Gen2Controller(hid_device* dev_handle, const char* path, std::string dev_name);
    ~SteelSeriesRival3Gen2Controller();

    std::string     GetDeviceLocation();
    std::string     GetNameString();
    std::string     GetSerialString();

    void            SetColors(const RGBColor* colors);

private:
    hid_device*     dev;
    std::string     location;
    std::string     name;
};
