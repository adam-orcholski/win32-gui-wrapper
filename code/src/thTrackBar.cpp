#include "thTrackBar.h"

#define CLASS_NAME TEXT( "thTrackBar")
#define WIN32_CLASS_NAME TRACKBAR_CLASS
#define DEFAULT_TEXT TEXT( "")

#define DEFAULT_WIDTH  200
#define DEFAULT_HEIGHT 32

int thTrackBar::m_indexPool = 1;

LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thTrackBar::thTrackBar( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;
    INITCOMMONCONTROLSEX iccx = { 0 };

    iccx.dwSize = sizeof( INITCOMMONCONTROLSEX);
    iccx.dwICC = ICC_BAR_CLASSES;

    if ( FALSE == InitCommonControlsEx( &iccx))
    {
        MSG_ERROR( TEXT( "InitCommonControlsEx ICC_BAR_CLASSES failed with error = 0x%X"), GetLastError());
    }

    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     0;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD | WS_TABSTOP | TBS_AUTOTICKS | TBS_HORZ;
    this->m_sWindowArgs.nWidth =        DEFAULT_WIDTH;
    this->m_sWindowArgs.nHeight =       DEFAULT_HEIGHT;
    this->m_sWindowArgs.hMenu =         reinterpret_cast< HMENU>( this->m_id);
    this->m_sWindowArgs.lpParam =       this;

    this->create();

    if ( FALSE == SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, reinterpret_cast< DWORD_PTR>( this)))
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

int thTrackBar::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;

    int debugIndex = this->m_indexPool;
    this->m_indexPool++;

    TH_LEAVE_OBJECT_FUNCTION;
    return debugIndex;
}

void thTrackBar::SetRange( int a_min, int a_max)
{
    SendMessage( this->m_hWinHandle, TBM_SETRANGEMIN, FALSE, static_cast< LPARAM>( a_min));
    SendMessage( this->m_hWinHandle, TBM_SETRANGEMAX, TRUE, static_cast< LPARAM>( a_max));
}

int thTrackBar::GetMin() const
{
    return static_cast< int>( SendMessage( this->m_hWinHandle, TBM_GETRANGEMIN, 0, 0));
}

int thTrackBar::GetMax() const
{
    return static_cast< int>( SendMessage( this->m_hWinHandle, TBM_GETRANGEMAX, 0, 0));
}

void thTrackBar::SetPosition( int a_position)
{
    SendMessage( this->m_hWinHandle, TBM_SETPOS, TRUE, static_cast< LPARAM>( a_position));
}

int thTrackBar::GetPosition() const
{
    return static_cast< int>( SendMessage( this->m_hWinHandle, TBM_GETPOS, 0, 0));
}

LRESULT thTrackBar::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
    return 0;
}

LRESULT thTrackBar::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return 0;
}

LRESULT thTrackBar::processScrollMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    if ( OnChange)
    {
        OnChange( this, { a_uMsg, a_wParam, a_lParam });
    }

    return 1;
}
