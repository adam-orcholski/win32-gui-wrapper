#include "thEditBox.h"

/* Defines */
#define CLASS_NAME TEXT("thEditBox")
#define WIN32_CLASS_NAME TEXT("EDIT")
#define DEFAULT_TEXT TEXT("")

#define DEFAULT_WIDTH  75
#define DEFAULT_HEIGHT 20

/* Local Memory */
int thEditBox::m_indexPool = 1;

/* Prototypes */
LRESULT CALLBACK ChildWindProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thEditBox::thEditBox( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;

    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     WS_EX_CLIENTEDGE;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_TABSTOP | WS_VISIBLE | WS_CHILD | ES_LEFT | ES_AUTOHSCROLL;
    this->m_sWindowArgs.nWidth =        DEFAULT_WIDTH;
    this->m_sWindowArgs.nHeight =       DEFAULT_HEIGHT;
    this->m_sWindowArgs.hMenu =         reinterpret_cast< HMENU>( this->m_id);;
    this->m_sWindowArgs.lpParam =       this;

    this->create();

    BOOL fResult = SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, reinterpret_cast< DWORD_PTR>( this));

    if ( FALSE == fResult)
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

void thEditBox::SetCaretPosition( uint32_t a_u32Position)
{
    SendMessage( this->m_hWinHandle, EM_SETSEL, a_u32Position, a_u32Position);
}

bool thEditBox::GetReadOnly() const
{
    return 0 != ( GetWindowLongPtr( m_hWinHandle, GWL_STYLE) & ES_READONLY);
}

void thEditBox::SetReadOnly( bool a_readOnly)
{
    SendMessage( m_hWinHandle, EM_SETREADONLY, a_readOnly ? TRUE : FALSE, 0);
}

bool thEditBox::GetPassword() const
{
    return 0 != SendMessage( m_hWinHandle, EM_GETPASSWORDCHAR, 0, 0);
}

void thEditBox::SetPassword( bool a_password)
{
    SendMessage( m_hWinHandle, EM_SETPASSWORDCHAR, a_password ? static_cast< WPARAM>( TEXT( '*')) : 0, 0);
    InvalidateRect( m_hWinHandle, nullptr, TRUE);
}

uint32_t thEditBox::GetMaxLength() const
{
    return static_cast< uint32_t>( SendMessage( m_hWinHandle, EM_GETLIMITTEXT, 0, 0));
}

void thEditBox::SetMaxLength( uint32_t a_maxLength)
{
    SendMessage( m_hWinHandle, EM_SETLIMITTEXT, a_maxLength, 0);
}

void thEditBox::GetSelection( uint32_t & a_start, uint32_t & a_end) const
{
    DWORD start = 0;
    DWORD end = 0;
    SendMessage( m_hWinHandle, EM_GETSEL, reinterpret_cast< WPARAM>( &start), reinterpret_cast< LPARAM>( &end));
    a_start = start;
    a_end = end;
}

void thEditBox::SetSelection( uint32_t a_start, uint32_t a_end)
{
    SendMessage( m_hWinHandle, EM_SETSEL, a_start, a_end);
}

int thEditBox::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;

    int dReturn = this->m_indexPool;
    this->m_indexPool++;

    TH_LEAVE_OBJECT_FUNCTION;
    return dReturn;
}

// WPARAM is key code: https://msdn.microsoft.com/en-us/library/windows/desktop/dd375731%28v=vs.85%29.aspx
// LPARAM is https://msdn.microsoft.com/en-us/library/windows/desktop/ms646280%28v=vs.85%29.aspx
// note: An application should return zero if it processes this message.
LRESULT thEditBox::onKeyDown( WPARAM a_wParam, LPARAM a_lParam)
{
    LRESULT tResult = 0;

    MSG_LOG( TEXT( "WM_KEYDOWN"));

    if ( nullptr != OnKeyDown)
    {
        thKeyEvent key{};
        key.virtualKey = static_cast< UINT>( a_wParam);
        key.keyData = a_lParam;
        key.native = { WM_KEYDOWN, a_wParam, a_lParam };
        tResult = this->OnKeyDown( this, key);
    }

    return tResult;
}

LRESULT thEditBox::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    LRESULT tResult = 0; // should return 1 if not used (no CB registered)

    TH_LEAVE_OBJECT_FUNCTION;
    return tResult;
}

LRESULT thEditBox::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    //TH_ENTER_OBJECT_FUNCTION;
    LRESULT tResult = 0;
    NMHDR * pData = reinterpret_cast< NMHDR*>( a_lParam);

    if ( pData)
    {
        MSG_ERROR( TEXT( "WM_NOTIFY: hwndFrom=0x%X, idFrom=%d, code=0x%X"), pData->hwndFrom, pData->idFrom, pData->code);
    }

    //TH_LEAVE_OBJECT_FUNCTION;
    return tResult;
}