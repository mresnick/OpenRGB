/*---------------------------------------------------------*\
| SteelSeriesRival3Gen2Controller.cpp                       |
|                                                           |
|   Driver for SteelSeries Rival 3 Gen 2                    |
|                                                           |
|   mresnick                                  24 Dec 2026   |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <string.h>
#include "SteelSeriesRival3Gen2Controller.h"
#include "StringUtils.h"

SteelSeriesRival3Gen2Controller::SteelSeriesRival3Gen2Controller(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev         = dev_handle;
    location    = path;
    name        = dev_name;
}

SteelSeriesRival3Gen2Controller::~SteelSeriesRival3Gen2Controller()
{
    hid_close(dev);
}

std::string SteelSeriesRival3Gen2Controller::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string SteelSeriesRival3Gen2Controller::GetNameString()
{
    return(name);
}

std::string SteelSeriesRival3Gen2Controller::GetSerialString()
{
    wchar_t serial_string[128];
    int     ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

void SteelSeriesRival3Gen2Controller::SetColors(const RGBColor* colors)
{
    unsigned char usb_buf[STEELSERIES_RIVAL_3_GEN_2_PACKET_SIZE];

    /*-----------------------------------------------------*\
    | Set up packet, byte 0 is the report ID.  The colors   |
    | are only shown, not saved to the mouse.               |
    \*-----------------------------------------------------*/
    memset(usb_buf, 0x00, sizeof(usb_buf));

    usb_buf[1]  = STEELSERIES_RIVAL_3_GEN_2_CMD_COLORS;
    usb_buf[2]  = STEELSERIES_RIVAL_3_GEN_2_ALL_ZONES;

    for(unsigned int led_idx = 0; led_idx < STEELSERIES_RIVAL_3_GEN_2_LED_COUNT; led_idx++)
    {
        usb_buf[3 + (led_idx * 3)]  = RGBGetRValue(colors[led_idx]);
        usb_buf[4 + (led_idx * 3)]  = RGBGetGValue(colors[led_idx]);
        usb_buf[5 + (led_idx * 3)]  = RGBGetBValue(colors[led_idx]);
    }

    if(hid_write(dev, usb_buf, sizeof(usb_buf)) < 0)
    {
        return;
    }

    /*-----------------------------------------------------*\
    | The mouse answers each command.  Wait for the answer  |
    | so that it does not get more commands than it can     |
    | handle.  Skip a few late answers at most.             |
    \*-----------------------------------------------------*/
    for(unsigned int read_idx = 0; read_idx < 4; read_idx++)
    {
        int ret = hid_read_timeout(dev, usb_buf, sizeof(usb_buf), STEELSERIES_RIVAL_3_GEN_2_REPLY_TIMEOUT_MS);

        if((ret <= 0) || (usb_buf[0] == STEELSERIES_RIVAL_3_GEN_2_CMD_COLORS))
        {
            break;
        }
    }
}
