#include "thTooltip.h"

#include <vector>

#define CLASS_NAME TEXT( "thTooltip")
#define WIN32_CLASS_NAME TOOLTIPS_CLASS

int thTooltip::m_indexPool = 1;

LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thTooltip::thTooltip( thWindow * a_pParent)
    :
    thWindow( a_pParent, 0, 0)
{
    TH_ENTER_FUNCTION;
    INITCOMMONCONTROLSEX iccx = { 0 };

    iccx.dwSize = sizeof( INITCOMMONCONTROLSEX);
    iccx.dwICC = ICC_WIN95_CLASSES;

    if ( FALSE == InitCommonControlsEx( &iccx))
    {
        MSG_ERROR( TEXT( "InitCommonControlsEx ICC_WIN95_CLASSES failed with error = 0x%X"), GetLastError());
    }

    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  TEXT( "");
    this->m_sWindowArgs.dwStyle =       WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP;
    this->m_sWindowArgs.nWidth =        CW_USEDEFAULT;
    this->m_sWindowArgs.nHeight =       CW_USEDEFAULT;
    this->m_sWindowArgs.hMenu =         NULL;
    this->m_sWindowArgs.lpParam =       this;

    this->create();

    this->Anchors.Left = true;
    this->Anchors.Right = false;
    this->Anchors.Top = true;
    this->Anchors.Bottom = false;

    if ( this->m_hWinHandle)
    {
        SetWindowPos( this->m_hWinHandle, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SendMessage( this->m_hWinHandle, TTM_ACTIVATE, TRUE, 0);
    }

    if ( this->m_hWinHandle && FALSE == SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, reinterpret_cast< DWORD_PTR>( this)))
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

int thTooltip::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;

    int debugIndex = this->m_indexPool;
    this->m_indexPool++;

    TH_LEAVE_OBJECT_FUNCTION;
    return debugIndex;
}

void thTooltip::fillToolInfo( TOOLINFO & a_info, thWindow * a_window) const
{
    a_info = {};
    a_info.cbSize = sizeof( TOOLINFO);
    a_info.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
    a_info.hwnd = a_window->GetHandle();
    a_info.uId = reinterpret_cast< UINT_PTR>( a_window->GetHandle());
}

void thTooltip::AddTool( thWindow * a_window, const thString & a_text)
{
    if (( nullptr == a_window) || ( NULL == this->m_hWinHandle) || ( NULL == a_window->GetHandle()))
    {
        return;
    }

    const HWND tool = a_window->GetHandle();
    const bool exists = m_texts.find( tool) != m_texts.end();
    m_texts[ tool] = a_text;

    TOOLINFO info{};
    fillToolInfo( info, a_window);
    info.lpszText = const_cast< LPTSTR>( m_texts[ tool].c_str());

    if ( exists)
    {
        SendMessage( this->m_hWinHandle, TTM_UPDATETIPTEXT, 0, reinterpret_cast< LPARAM>( &info));
    }
    else
    {
        SendMessage( this->m_hWinHandle, TTM_ADDTOOL, 0, reinterpret_cast< LPARAM>( &info));
    }
}

void thTooltip::SetText( thWindow * a_window, const thString & a_text)
{
    if (( nullptr == a_window) || ( NULL == this->m_hWinHandle) || ( NULL == a_window->GetHandle()))
    {
        return;
    }

    const HWND tool = a_window->GetHandle();
    m_texts[ tool] = a_text;

    TOOLINFO info{};
    fillToolInfo( info, a_window);
    info.lpszText = const_cast< LPTSTR>( m_texts[ tool].c_str());
    SendMessage( this->m_hWinHandle, TTM_UPDATETIPTEXT, 0, reinterpret_cast< LPARAM>( &info));
}

thString thTooltip::GetText( thWindow * a_window) const
{
    if (( nullptr == a_window) || ( NULL == this->m_hWinHandle) || ( NULL == a_window->GetHandle()))
    {
        return thString();
    }

    std::vector< TCHAR> buffer( 512);
    TOOLINFO info{};
    fillToolInfo( info, a_window);
    info.lpszText = buffer.data();

    SendMessage( this->m_hWinHandle, TTM_GETTEXT, buffer.size(), reinterpret_cast< LPARAM>( &info));
    if ( buffer[ 0] != TEXT( '\0'))
    {
        return thString( buffer.data());
    }

    const auto found = m_texts.find( a_window->GetHandle());
    if ( found != m_texts.end())
    {
        return found->second;
    }

    return thString();
}

void thTooltip::RemoveTool( thWindow * a_window)
{
    if (( nullptr == a_window) || ( NULL == this->m_hWinHandle) || ( NULL == a_window->GetHandle()))
    {
        return;
    }

    TOOLINFO info{};
    fillToolInfo( info, a_window);
    SendMessage( this->m_hWinHandle, TTM_DELTOOL, 0, reinterpret_cast< LPARAM>( &info));
    m_texts.erase( a_window->GetHandle());
}

LRESULT thTooltip::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
    return 0;
}

LRESULT thTooltip::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return 0;
}
