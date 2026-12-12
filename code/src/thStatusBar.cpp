#include "thStatusBar.h"

#include <vector>

#define CLASS_NAME TEXT( "thStatusBar")
#define WIN32_CLASS_NAME STATUSCLASSNAME
#define DEFAULT_TEXT TEXT( "")

int thStatusBar::m_indexPool = 1;

LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thStatusBar::thStatusBar( thWindow * a_pParent, int a_posX, int a_posY)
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
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD | SBARS_SIZEGRIP | CCS_BOTTOM;
    this->m_sWindowArgs.nWidth =        CW_USEDEFAULT;
    this->m_sWindowArgs.nHeight =       CW_USEDEFAULT;
    this->m_sWindowArgs.hMenu =         reinterpret_cast< HMENU>( this->m_id);
    this->m_sWindowArgs.lpParam =       this;

    this->create();

    this->Anchors.Left = true;
    this->Anchors.Right = true;
    this->Anchors.Top = false;
    this->Anchors.Bottom = false;

    if ( FALSE == SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, reinterpret_cast< DWORD_PTR>( this)))
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

int thStatusBar::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;

    int debugIndex = this->m_indexPool;
    this->m_indexPool++;

    TH_LEAVE_OBJECT_FUNCTION;
    return debugIndex;
}

void thStatusBar::SetParts( const std::vector< int> & a_edges)
{
    std::vector< int> edges = a_edges;

    if ( edges.empty())
    {
        edges.push_back( -1);
    }

    SendMessage(
        this->m_hWinHandle,
        SB_SETPARTS,
        static_cast< WPARAM>( edges.size()),
        reinterpret_cast< LPARAM>( edges.data()));
}

int thStatusBar::GetPartCount() const
{
    return static_cast< int>( SendMessage( this->m_hWinHandle, SB_GETPARTS, 0, 0));
}

void thStatusBar::SetText( int a_part, const thString & a_text)
{
    SendMessage(
        this->m_hWinHandle,
        SB_SETTEXT,
        static_cast< WPARAM>( a_part),
        reinterpret_cast< LPARAM>( a_text.c_str()));
}

thString thStatusBar::GetText( int a_part) const
{
    const LRESULT info = SendMessage( this->m_hWinHandle, SB_GETTEXTLENGTH, static_cast< WPARAM>( a_part), 0);
    const int length = LOWORD( info);

    if ( length <= 0)
    {
        return thString();
    }

    std::vector< TCHAR> buffer( static_cast< size_t>( length) + 1);
    SendMessage( this->m_hWinHandle, SB_GETTEXT, static_cast< WPARAM>( a_part), reinterpret_cast< LPARAM>( buffer.data()));
    return thString( buffer.data());
}

LRESULT thStatusBar::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
    return 0;
}

LRESULT thStatusBar::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return 0;
}
