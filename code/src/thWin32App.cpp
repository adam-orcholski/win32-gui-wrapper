#include "thWin32App.h"
#include "thWindow.h"
#include "thMDIChild.h"

// TODO: Fix this workarounds. Those two global variables should be held in thWin32App.
// Note: Win32 application assumes there is always only one MDI client object.
extern thMDIClient *            g_pMDI_client;
extern std::vector< thForm*>    g_forms;

namespace
{
    void translateMessage( MSG & a_message)
    {
        BOOL message_translated = FALSE;

        // Capture default shortcuts for MDI client (like ctrl + tab).
        if ( g_pMDI_client)
        {
            HWND mdi_client_handle = g_pMDI_client->GetHandle();
            
            message_translated = TranslateMDISysAccel( mdi_client_handle, &a_message);
        }

        if ( FALSE == message_translated)
        {
            // Each thForm key press must be translated separately.
            // Otherwise TAB key wont switch Focus, etc.
            for ( const auto i: g_forms)
            {
                HWND form_handle = i->GetHandle();
                message_translated = IsDialogMessage( form_handle, &a_message);

                if ( FALSE != message_translated)
                {
                    break;
                }
            }
        }

        if ( FALSE == message_translated)
        {
            TranslateMessage( &a_message);
            DispatchMessage( &a_message);
        }
    }
}

void thWin32App::Terminate( int a_nExitCode)
{
    TH_ENTER_FUNCTION;

    ::PostQuitMessage( a_nExitCode);

    TH_LEAVE_FUNCTION;
}

int thWin32App::Run()
{
    TH_ENTER_FUNCTION;

    MSG message = { 0 };

    for (;;)
    {
        BOOL is_message_received = GetMessage( &message, NULL, 0, 0);

        switch ( is_message_received)
        {
        case 0:
            TH_LEAVE_FUNCTION;
            return static_cast< int>( message.wParam);
        case -1:
            MSG_ERROR(TEXT("GetMessage failed with error = 0x%X"), GetLastError());
            TH_LEAVE_FUNCTION;
            return -1;
        default:
            translateMessage( message);
            break;
        }
    }
}
