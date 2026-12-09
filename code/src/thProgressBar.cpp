#include "thProgressBar.h"

#define CLASS_NAME TEXT( "thProgressBar")
#define WIN32_CLASS_NAME PROGRESS_CLASS
#define DEFAULT_TEXT TEXT( "")

#define DEFAULT_WIDTH  200
#define DEFAULT_HEIGHT 20

int thProgressBar::m_indexPool = 1;

LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thProgressBar::thProgressBar( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;
    INITCOMMONCONTROLSEX iccx = { 0 };

    iccx.dwSize = sizeof( INITCOMMONCONTROLSEX);
    iccx.dwICC = ICC_PROGRESS_CLASS;

    if ( FALSE == InitCommonControlsEx( &iccx))
    {
        MSG_ERROR( TEXT( "InitCommonControlsEx ICC_PROGRESS_CLASS failed with error = 0x%X"), GetLastError());
    }

    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     0;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD | PBS_SMOOTH;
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

int thProgressBar::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;

    int debugIndex = this->m_indexPool;
    this->m_indexPool++;

    TH_LEAVE_OBJECT_FUNCTION;
    return debugIndex;
}

void thProgressBar::SetRange( int a_min, int a_max)
{
    SendMessage(
        this->m_hWinHandle,
        PBM_SETRANGE32,
        static_cast< WPARAM>( a_min),
        static_cast< LPARAM>( a_max));
}

int thProgressBar::GetMin() const
{
    PBRANGE range = { 0 };
    SendMessage( this->m_hWinHandle, PBM_GETRANGE, TRUE, reinterpret_cast< LPARAM>( &range));
    return range.iLow;
}

int thProgressBar::GetMax() const
{
    PBRANGE range = { 0 };
    SendMessage( this->m_hWinHandle, PBM_GETRANGE, FALSE, reinterpret_cast< LPARAM>( &range));
    return range.iHigh;
}

void thProgressBar::SetPosition( int a_position)
{
    SendMessage( this->m_hWinHandle, PBM_SETPOS, static_cast< WPARAM>( a_position), 0);
}

int thProgressBar::GetPosition() const
{
    return static_cast< int>( SendMessage( this->m_hWinHandle, PBM_GETPOS, 0, 0));
}

void thProgressBar::SetMarquee( bool_t a_on, int a_updateMs)
{
    LONG_PTR style = GetWindowLongPtr( this->m_hWinHandle, GWL_STYLE);

    if ( a_on)
    {
        style |= PBS_MARQUEE;
    }
    else
    {
        style &= ~static_cast< LONG_PTR>( PBS_MARQUEE);
    }

    SetWindowLongPtr( this->m_hWinHandle, GWL_STYLE, style);
    SendMessage(
        this->m_hWinHandle,
        PBM_SETMARQUEE,
        a_on ? TRUE : FALSE,
        static_cast< LPARAM>( a_updateMs));
    this->m_marquee = a_on;
}

bool_t thProgressBar::GetMarquee() const
{
    return this->m_marquee;
}

LRESULT thProgressBar::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
    return 0;
}

LRESULT thProgressBar::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return 0;
}
