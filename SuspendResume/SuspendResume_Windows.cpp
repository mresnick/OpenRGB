/*---------------------------------------------------------*\
| SuspendResume_Windows.cpp                                 |
|                                                           |
|   Suspend/resume Windows implementation                   |
|                                                           |
|   Zach Deibert (zachdeibert)                  12 Nov 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <chrono>
#include "LogManager.h"
#include "SuspendResume_Windows.h"
#include "windows.h"
#include "powrprof.h"

SuspendResumeListener::SuspendResumeListener()
{
    QCoreApplication::instance()->installNativeEventFilter(this);

    DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS parameters;
    parameters.Callback = (PDEVICE_NOTIFY_CALLBACK_ROUTINE)PowerCallback;
    parameters.Context  = this;

    DWORD status = PowerRegisterSuspendResumeNotification(DEVICE_NOTIFY_CALLBACK, &parameters, (PHPOWERNOTIFY)&power_notify_handle);

    if(status != ERROR_SUCCESS)
    {
        LOG_WARNING("[SuspendResume] Could not register for suspend notifications, error %lu", status);
        power_notify_handle = nullptr;
    }
}

SuspendResumeListener::~SuspendResumeListener()
{
    if(power_notify_handle != nullptr)
    {
        PowerUnregisterSuspendResumeNotification((HPOWERNOTIFY)power_notify_handle);
    }

    QCoreApplication::instance()->removeNativeEventFilter(this);
}

unsigned long __stdcall SuspendResumeListener::PowerCallback(void* context, unsigned long type, void* /*setting*/)
{
    SuspendResumeListener* this_obj = (SuspendResumeListener*)context;

    if(type == PBT_APMSUSPEND)
    {
        /*-------------------------------------------------*\
        | Suspend is handled on the GUI thread, unless the  |
        | window message got there first.  Windows allows   |
        | about 2 seconds.                                  |
        \*-------------------------------------------------*/
        std::unique_lock<std::mutex> lock(this_obj->suspend_mutex);
        unsigned int count = this_obj->resume_count;

        QMetaObject::invokeMethod(QCoreApplication::instance(), [this_obj, count]()
        {
            /*---------------------------------------------*\
            | Too late if the computer has resumed since    |
            \*---------------------------------------------*/
            if(this_obj->resume_count == count)
            {
                this_obj->HandleSuspend();
            }
        }, Qt::QueuedConnection);

        this_obj->suspend_cv.wait_for(lock, std::chrono::milliseconds(1900), [this_obj]{ return(this_obj->suspend_done); });
    }

    return(ERROR_SUCCESS);
}

void SuspendResumeListener::HandleSuspend()
{
    {
        std::lock_guard<std::mutex> lock(suspend_mutex);

        if(suspend_started)
        {
            return;
        }

        suspend_started = true;
    }

    OnSuspend();

    {
        std::lock_guard<std::mutex> lock(suspend_mutex);
        suspend_done = true;
    }

    suspend_cv.notify_all();
}

void SuspendResumeListener::HandleResume()
{
    {
        std::lock_guard<std::mutex> lock(suspend_mutex);
        suspend_started = false;
        suspend_done    = false;
        resume_count++;
    }

    OnResume();
}

bool SuspendResumeListener::nativeEventFilter(const QByteArray &event_type, void *message, NEFResultType *result)
{
    (void)result;
    if(event_type == "windows_generic_MSG")
    {
        switch(((MSG *)message)->message)
        {
            case WM_POWERBROADCAST:
                switch(((MSG *)message)->wParam)
                {
                    case PBT_APMSUSPEND:
                        HandleSuspend();
                        break;
                    case PBT_APMRESUMEAUTOMATIC:
                        HandleResume();
                        break;
                }
                break;
        }
    }
    return false;
}
