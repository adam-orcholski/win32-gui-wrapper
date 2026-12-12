#include "thWin32App.h"

std::vector< thForm *> thWin32App::s_forms;

void thWin32App::registerForm( thForm * a_form)
{
    if ( a_form)
    {
        s_forms.push_back( a_form);
    }
}

void thWin32App::unregisterForm( thForm * a_form)
{
    for ( auto it = s_forms.begin(); it != s_forms.end(); ++it)
    {
        if ( *it == a_form)
        {
            s_forms.erase( it);
            break;
        }
    }
}

void thWin32App::translateMessage( MSG & a_message)
{
    BOOL message_translated = FALSE;

    const std::vector< thForm *> forms = s_forms;
    const HACCEL accel = this->Accelerators.GetHandle();

    if ( accel)
    {
        HWND target = GetActiveWindow();

        if ( target)
        {
            target = GetAncestor( target, GA_ROOT);
        }

        if ( NULL == target)
        {
            for ( thForm * form : forms)
            {
                if ( form && form->GetHandle() && IsWindow( form->GetHandle()))
                {
                    target = form->GetHandle();
                    break;
                }
            }
        }

        if ( target && IsWindow( target))
        {
            message_translated = TranslateAccelerator( target, accel, &a_message);
        }
    }

    if ( FALSE == message_translated)
    {
        for ( thForm * form : forms)
        {
            if ( nullptr == form)
            {
                continue;
            }

            const HWND mdi_client = form->GetMDIClientHandle();

            if ( mdi_client && IsWindow( mdi_client))
            {
                message_translated = TranslateMDISysAccel( mdi_client, &a_message);

                if ( FALSE != message_translated)
                {
                    break;
                }
            }
        }
    }

    if ( FALSE == message_translated)
    {
        for ( thForm * form : forms)
        {
            if ( nullptr == form)
            {
                continue;
            }

            const HWND form_handle = form->GetHandle();

            if (( NULL == form_handle) || ( FALSE == IsWindow( form_handle)))
            {
                continue;
            }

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
        if ( this->OnIdle)
        {
            const BOOL peeked = PeekMessage( &message, NULL, 0, 0, PM_REMOVE);

            if ( peeked)
            {
                if ( WM_QUIT == message.message)
                {
                    TH_LEAVE_FUNCTION;
                    return static_cast< int>( message.wParam);
                }

                this->translateMessage( message);
            }
            else
            {
                const int keep_going = this->OnIdle();

                if ( 0 == keep_going)
                {
                    WaitMessage();
                }
            }
        }
        else
        {
            BOOL is_message_received = GetMessage( &message, NULL, 0, 0);

            switch ( is_message_received)
            {
            case 0:
                TH_LEAVE_FUNCTION;
                return static_cast< int>( message.wParam);
            case -1:
                MSG_ERROR( TEXT( "GetMessage failed with error = 0x%X"), GetLastError());
                TH_LEAVE_FUNCTION;
                return -1;
            default:
                this->translateMessage( message);
                break;
            }
        }
    }
}
