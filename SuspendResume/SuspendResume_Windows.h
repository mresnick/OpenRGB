/*---------------------------------------------------------*\
| SuspendResume_Windows.h                                   |
|                                                           |
|   Suspend/resume Windows implementation                   |
|                                                           |
|   Zach Deibert (zachdeibert)                  12 Nov 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <condition_variable>
#include <mutex>
#include <QAbstractNativeEventFilter>
#include <QByteArray>
#include <QCoreApplication>
#include "SuspendResume.h"

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#define NEFResultType long
#else
#define NEFResultType qintptr
#endif

class SuspendResumeListener : public SuspendResumeListenerBase, private QAbstractNativeEventFilter
{
protected:
    SuspendResumeListener();
    virtual ~SuspendResumeListener();

private:
    bool nativeEventFilter(const QByteArray &event_type, void *message, NEFResultType *result);

    /*-----------------------------------------------------*\
    | Windows does not reliably wait for a window to finish |
    | handling WM_POWERBROADCAST before it sleeps, so also  |
    | register a callback and hold sleep there until the    |
    | GUI thread is done                                    |
    \*-----------------------------------------------------*/
    static unsigned long __stdcall  PowerCallback(void* context, unsigned long type, void* setting);
    void                            HandleSuspend();
    void                            HandleResume();

    void*                   power_notify_handle = nullptr;
    std::mutex              suspend_mutex;
    std::condition_variable suspend_cv;
    bool                    suspend_started     = false;
    bool                    suspend_done        = false;
    unsigned int            resume_count        = 0;
};
