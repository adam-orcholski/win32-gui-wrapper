#pragma once

#include <Windows.h>
#include "thWindow.h"

// Drive posted messages without thWin32App::Run().
struct thTestPump
{
    inline static bool quitPosted = false;
    inline static int  quitCode = 0;

    static void ResetQuit()
    {
        quitPosted = false;
        quitCode = 0;
    }

    static void Drain()
    {
        MSG msg{};

        while ( PeekMessage( &msg, nullptr, 0, 0, PM_REMOVE))
        {
            if ( WM_QUIT == msg.message)
            {
                quitPosted = true;
                quitCode = static_cast< int>( msg.wParam);
                continue;
            }

            TranslateMessage( &msg);
            DispatchMessage( &msg);
        }
    }

    // HWND must be destroyed while the C++ wrapper is still alive.
    struct AutoDestroy
    {
        thWindow & window;

        explicit AutoDestroy( thWindow & a_window) : window( a_window) {}

        ~AutoDestroy()
        {
            if ( window.GetHandle())
            {
                window.Destroy();
            }
            thTestPump::Drain();
        }
    };
};
