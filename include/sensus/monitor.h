/**
 * @file include\sensus\monitor.h
 * @brief Sensus::Monitor API
 */

#ifndef _SENSUS_MONITOR_H
#define _SENSUS_MONITOR_H 1

#include <QtCore/QtCore>
#include <windows.h>

namespace Monitor {
    void Print(const char *format, ...);
    void Warn(const char *format, ...);
    void Error(const char *format, ...);
    void Clear();

    // Ask the user something and wait for the answer
    bool Ask(QString &answer, const char *question, ...);
    bool AskNumber(int &answer, const char *question, ...);

    // Options are separated by |, returns the index of the chosen one
    int Choose(const char *options, const char *question, ...);
    bool Wait(DWORD milliseconds);
}

// This is your entrypoint. It has its own thread, and should return soon after Wait, Ask,
// AskNumber (false) or Choose (-1) say that the app is closing.
void AppMain();

#endif
