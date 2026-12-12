#include "thTabControl.h"

#define CLASS_NAME TEXT( "thTabControl")
#define PAGE_CLASS_NAME TEXT( "thTabPage")
#define WIN32_CLASS_NAME WC_TABCONTROL
#define PAGE_WIN32_CLASS TEXT( "STATIC")
#define DEFAULT_TEXT TEXT( "")

#define DEFAULT_WIDTH  280
#define DEFAULT_HEIGHT 180

int thTabControl::m_indexPool = 1;
int thTabPage::m_indexPool = 1;

LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thTabControl::thTabControl( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;
    INITCOMMONCONTROLSEX iccx = { 0 };

    iccx.dwSize = sizeof( INITCOMMONCONTROLSEX);
    iccx.dwICC = ICC_TAB_CLASSES;

    if ( FALSE == InitCommonControlsEx( &iccx))
    {
        MSG_ERROR( TEXT( "InitCommonControlsEx ICC_TAB_CLASSES failed with error = 0x%X"), GetLastError());
    }

    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     0;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_TABSTOP | TCS_TABS;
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

int thTabControl::getDebugIndex()
{
    int debugIndex = this->m_indexPool;
    this->m_indexPool++;
    return debugIndex;
}

void thTabControl::layoutPages()
{
    RECT rc = { 0 };
    GetClientRect( this->m_hWinHandle, &rc);
    TabCtrl_AdjustRect( this->m_hWinHandle, FALSE, &rc);

    const int width = rc.right - rc.left;
    const int height = rc.bottom - rc.top;

    if ( width <= 0 || height <= 0)
    {
        return;
    }

    for ( auto & page : this->m_pages)
    {
        SetWindowPos(
            page->GetHandle(),
            HWND_TOP,
            rc.left,
            rc.top,
            width,
            height,
            SWP_NOACTIVATE);
        page->StoreCurrentRect();
    }
}

void thTabControl::showSelectedPage()
{
    const int selected = this->GetCurrentPage();

    for ( int i = 0; i < static_cast< int>( this->m_pages.size()); ++i)
    {
        if ( i == selected)
        {
            this->m_pages[ static_cast< size_t>( i)]->Show();
        }
        else
        {
            this->m_pages[ static_cast< size_t>( i)]->Hide();
        }
    }
}

thTabPage * thTabControl::AddPage( const thString & a_caption)
{
    this->m_pages.push_back( std::make_unique< thTabPage>( this, a_caption));
    thTabPage * page = this->m_pages.back().get();
    this->layoutPages();
    this->showSelectedPage();
    return page;
}

void thTabControl::RemovePage( int a_index)
{
    if ( a_index < 0 || static_cast< size_t>( a_index) >= this->m_pages.size())
    {
        return;
    }

    TabCtrl_DeleteItem( this->m_hWinHandle, a_index);

    // HWND must go while the page wrapper still exists. ~thWindow does not DestroyWindow.
    if ( this->m_pages[ static_cast< size_t>( a_index)]->GetHandle())
    {
        this->m_pages[ static_cast< size_t>( a_index)]->Destroy();
    }

    this->m_pages.erase( this->m_pages.begin() + a_index);

    if ( this->m_pages.empty())
    {
        return;
    }

    if ( this->GetCurrentPage() < 0)
    {
        TabCtrl_SetCurSel( this->m_hWinHandle, static_cast< int>( this->m_pages.size()) - 1);
    }

    this->layoutPages();
    this->showSelectedPage();
}

thTabPage * thTabControl::GetPage( int a_index) const
{
    if ( a_index < 0 || static_cast< size_t>( a_index) >= this->m_pages.size())
    {
        return nullptr;
    }

    return this->m_pages[ static_cast< size_t>( a_index)].get();
}

int thTabControl::GetPageCount() const
{
    return static_cast< int>( this->m_pages.size());
}

void thTabControl::SetCurrentPage( int a_index)
{
    if ( a_index < 0 || static_cast< size_t>( a_index) >= this->m_pages.size())
    {
        return;
    }

    TabCtrl_SetCurSel( this->m_hWinHandle, a_index);
    this->showSelectedPage();
}

int thTabControl::GetCurrentPage() const
{
    return static_cast< int>( TabCtrl_GetCurSel( this->m_hWinHandle));
}

LRESULT thTabControl::onResize( HWND a_hwnd, WPARAM a_wParam, LPARAM a_lParam)
{
    const LRESULT result = thWindow::onResize( a_hwnd, a_wParam, a_lParam);
    this->layoutPages();
    return result;
}

LRESULT thTabControl::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return 0;
}

LRESULT thTabControl::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    const NMHDR * const header = reinterpret_cast< NMHDR *>( a_lParam);

    if ( header && TCN_SELCHANGE == header->code)
    {
        this->showSelectedPage();

        if ( OnChange)
        {
            OnChange( this, { a_uMsg, a_wParam, a_lParam });
        }
    }

    return 0;
}

thTabPage::thTabPage( thTabControl * a_pParent, const thString & a_caption)
    :
    thWindow( a_pParent, 0, 0)
{
    TH_ENTER_FUNCTION;

    TCITEM item = { 0 };
    thString caption = a_caption;
    item.mask = TCIF_TEXT;
    item.pszText = const_cast< LPTSTR>( caption.c_str());
    TabCtrl_InsertItem( a_pParent->GetHandle(), TabCtrl_GetItemCount( a_pParent->GetHandle()), &item);

    this->m_name = PAGE_CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     0;
    this->m_sWindowArgs.lpClassName =   PAGE_WIN32_CLASS;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    this->m_sWindowArgs.nWidth =        10;
    this->m_sWindowArgs.nHeight =       10;
    this->m_sWindowArgs.hMenu =         reinterpret_cast< HMENU>( this->m_id);
    this->m_sWindowArgs.lpParam =       this;

    this->create();

    if ( FALSE == SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, reinterpret_cast< DWORD_PTR>( this)))
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

int thTabPage::getDebugIndex()
{
    int debugIndex = this->m_indexPool;
    this->m_indexPool++;
    return debugIndex;
}

LRESULT thTabPage::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return thWindow::processCommandMessage( a_hwnd, a_uMsg, a_wParam, a_lParam);
}

LRESULT thTabPage::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return thWindow::processNotifyMessage( a_hwnd, a_uMsg, a_wParam, a_lParam);
}
