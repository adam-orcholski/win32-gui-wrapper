//http://msdn.microsoft.com/en-ms/library/windows/desktop/hh298386.aspx
// styles http://msdn.microsoft.com/en-us/library/windows/desktop/bb760439%28v=vs.85%29.aspx

#include "thToolbar.h"
#include "thImageList.h"

/* Defines */
#define CLASS_NAME TEXT( "thToolbar")
#define WIN32_CLASS_NAME TEXT( "ToolbarWindow32")
#define DEFAULT_TEXT TEXT( "Caption")

#define DEFAULT_WIDTH  CW_USEDEFAULT
#define DEFAULT_HEIGHT CW_USEDEFAULT

/* Local Memory */
int thToolbarItem::m_indexPool = 1;
int thToolbar::m_indexPool = 1;

/* Prototypes */
LRESULT CALLBACK ChildWindProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thToolbar::thToolbar( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY),
    Items( *this)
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

    this->m_sWindowArgs.dwExStyle =     0; // Comctl32, ver 6+
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD |  TBSTYLE_FLAT | TBSTYLE_TOOLTIPS; //WS_TABSTOP, CCS_NODIVIDER
    this->m_sWindowArgs.nWidth =        DEFAULT_WIDTH;
    this->m_sWindowArgs.nHeight =       DEFAULT_HEIGHT;
    this->m_sWindowArgs.hMenu =         reinterpret_cast< HMENU>( this->m_id);;
    this->m_sWindowArgs.lpParam =       this;

    this->create();

    SendMessage( this->m_hWinHandle, TB_BUTTONSTRUCTSIZE, static_cast< WPARAM>( sizeof( TBBUTTON)), 0);
    SendMessage( this->m_hWinHandle, TB_SETBITMAPSIZE, 0, MAKELPARAM( 0, 0));

    this->Anchors.Right = true;

    if ( FALSE == SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, reinterpret_cast< DWORD_PTR>( this)))
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thToolbar::~thToolbar()
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
}

void thToolbar::SetImageList( thImageList * a_list)
{
    HIMAGELIST handle = a_list ? a_list->GetHandle() : NULL;
    SendMessage( this->m_hWinHandle, TB_SETIMAGELIST, 0, reinterpret_cast< LPARAM>( handle));

    if ( handle)
    {
        int cx = 0;
        int cy = 0;
        ImageList_GetIconSize( handle, &cx, &cy);
        SendMessage( this->m_hWinHandle, TB_SETBITMAPSIZE, 0, MAKELPARAM( cx, cy));
    }
    else
    {
        SendMessage( this->m_hWinHandle, TB_SETBITMAPSIZE, 0, MAKELPARAM( 0, 0));
    }
}

int thToolbar::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;

    int debugIndex = this->m_indexPool;
    this->m_indexPool++;

    TH_LEAVE_OBJECT_FUNCTION;
    return debugIndex;
}


LRESULT thToolbar::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;

    LRESULT result = 0; // should return 1 if used by app

    thToolbarItem * pItem = this->Items.findItemById( LOWORD( a_wParam));

    if ( pItem)
    {
        result = pItem->processCommandMessage( a_uMsg, a_wParam, a_lParam);
    }

    TH_LEAVE_OBJECT_FUNCTION;
    return result;
}

// http://msdn.microsoft.com/en-us/library/windows/desktop/bb760435%28v=vs.85%29.aspx
LRESULT thToolbar::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    LRESULT result = 0; // should return 1 if used by app
    NMHDR * pData = reinterpret_cast< NMHDR*>( a_lParam);

    if ( nullptr == pData)
    {
        return 0;
    }

    if ( pData->idFrom == static_cast< WORD>( this->m_id))
    {
        result = 1;
    }
    else
    {
        thToolbarItem * pItem = this->Items.findItemById( pData->idFrom);

        if ( pItem)
        {
            result = pItem->processNotifyMessage( a_uMsg, a_wParam, a_lParam);
        }
    }

    return result;
}

/* thToolbarText */
thToolbarText::thToolbarText( thToolbarItem & a_parent) : m_parent( a_parent)
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

thToolbarText::~thToolbarText()
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

void thToolbarText::operator=( thString in)
{
    TH_ENTER_FUNCTION;

    m_parent.m_changedata.cbSize = sizeof( m_parent.m_changedata);
    m_parent.m_changedata.dwMask = TBIF_TEXT;
    m_parent.m_text = in;
    m_parent.m_changedata.pszText = const_cast< LPTSTR>( m_parent.m_text.c_str());

    SendMessage( this->m_parent.m_parent.m_hWinHandle,
        TB_SETBUTTONINFO,
        static_cast< WPARAM>( this->m_parent.m_data.idCommand),
        reinterpret_cast< LPARAM>( &this->m_parent.m_changedata));

    TH_LEAVE_FUNCTION;
}

/* thToolbarItem */

thToolbarItem::thToolbarItem( thToolbar & a_parent, int a_index, bool a_separator)
    :
    m_parent( a_parent),
    m_data{},
    m_changedata{},
    Text( *this),
    m_separator( a_separator)
{
    TH_ENTER_OBJECT_FUNCTION;

    m_data.idCommand = a_separator ? 0 : static_cast< int>( this->m_id);
    m_data.iBitmap = I_IMAGENONE;
    m_data.fsState = a_separator ? 0 : TBSTATE_ENABLED;
    m_data.fsStyle = a_separator ? BTNS_SEP : BTNS_BUTTON;
    m_data.iString = 0;

    SendMessage( m_parent.m_hWinHandle, TB_INSERTBUTTON, static_cast< WPARAM>( a_index), reinterpret_cast< LPARAM>( &m_data));

    TH_LEAVE_OBJECT_FUNCTION;
}

thToolbarItem::~thToolbarItem()
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
}

bool thToolbarItem::IsSeparator() const
{
    return m_separator;
}

int thToolbarItem::GetImageIndex() const
{
    TBBUTTONINFO info{};
    info.cbSize = sizeof( info);
    info.dwMask = TBIF_IMAGE;

    if ( -1 == SendMessage( m_parent.m_hWinHandle, TB_GETBUTTONINFO, static_cast< WPARAM>( m_data.idCommand), reinterpret_cast< LPARAM>( &info)))
    {
        return I_IMAGENONE;
    }

    return info.iImage;
}

void thToolbarItem::SetImageIndex( int a_index)
{
    if ( m_separator)
    {
        return;
    }

    m_changedata = {};
    m_changedata.cbSize = sizeof( m_changedata);
    m_changedata.dwMask = TBIF_IMAGE;
    m_changedata.iImage = a_index;
    m_data.iBitmap = a_index;

    SendMessage( m_parent.m_hWinHandle, TB_SETBUTTONINFO, static_cast< WPARAM>( m_data.idCommand), reinterpret_cast< LPARAM>( &m_changedata));
}

bool thToolbarItem::GetEnabled() const
{
    const LRESULT state = SendMessage( m_parent.m_hWinHandle, TB_GETSTATE, static_cast< WPARAM>( m_data.idCommand), 0);
    return ( -1 != state) && ( state & TBSTATE_ENABLED);
}

void thToolbarItem::SetEnabled( bool a_enabled)
{
    if ( m_separator)
    {
        return;
    }

    SendMessage( m_parent.m_hWinHandle, TB_ENABLEBUTTON, static_cast< WPARAM>( m_data.idCommand), MAKELONG( a_enabled ? TRUE : FALSE, 0));
}

bool thToolbarItem::GetChecked() const
{
    const LRESULT state = SendMessage( m_parent.m_hWinHandle, TB_GETSTATE, static_cast< WPARAM>( m_data.idCommand), 0);
    return ( -1 != state) && ( state & TBSTATE_CHECKED);
}

void thToolbarItem::SetChecked( bool a_checked)
{
    if ( m_separator)
    {
        return;
    }

    TBBUTTONINFO info{};
    info.cbSize = sizeof( info);
    info.dwMask = TBIF_STYLE | TBIF_STATE;
    SendMessage( m_parent.m_hWinHandle, TB_GETBUTTONINFO, static_cast< WPARAM>( m_data.idCommand), reinterpret_cast< LPARAM>( &info));
    info.fsStyle |= BTNS_CHECK;
    if ( a_checked)
    {
        info.fsState |= TBSTATE_CHECKED;
    }
    else
    {
        info.fsState = static_cast< BYTE>( info.fsState & ~TBSTATE_CHECKED);
    }
    SendMessage( m_parent.m_hWinHandle, TB_SETBUTTONINFO, static_cast< WPARAM>( m_data.idCommand), reinterpret_cast< LPARAM>( &info));
    m_data.fsStyle = info.fsStyle;
    m_data.fsState = info.fsState;
}

// thToolbarItem dont have any children windows on it, so function must return 1 (nonzero).
// if not, endless recursion loop will happen due to SendMessage in thWindow processCommandMessage.
LRESULT thToolbarItem::processCommandMessage( UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    LRESULT result = 1; // should return 1 if used by app

    MSG_LOG(TEXT("Toolbar Item CLICKED, Id=%d"), this->m_id);

    // for now: only button click event
    if ( nullptr != OnClick)
    {
        OnClick( this, { a_uMsg, a_wParam, a_lParam });
    }

    TH_LEAVE_OBJECT_FUNCTION;
    return result;
}

// thToolbarItem dont have any children windows on it, so function must return 1 (nonzero).
// if not, endless recursion loop will happen due to SendMessage in thWindow processNotifyMessage.
LRESULT thToolbarItem::processNotifyMessage(  UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    LRESULT result = 1;
    NMHDR * pData = reinterpret_cast< NMHDR*>( a_lParam);

    //MSG_LOG( TEXT( "%s - Not supported %X"), this->m_name.c_str(), pData->code);

    TH_LEAVE_OBJECT_FUNCTION;
    return result;
}

/* thToolbarItemList */

thToolbarItemList::thToolbarItemList( thToolbar & a_parent)
    :
    m_parent( a_parent),
    LastIndex( -1)
{
    TH_ENTER_FUNCTION;

    TH_LEAVE_FUNCTION;
}

thToolbarItemList::~thToolbarItemList()
{
    TH_ENTER_FUNCTION;
    
    for ( auto & i: this->m_items)
    {
        delete i;
    }

    TH_LEAVE_FUNCTION;
}

thToolbarItem * thToolbarItemList::findItemById( WORD a_searchedId)
{
    thToolbarItem * pFoundItem = nullptr;

    for ( auto & i : m_items)
    {
        if ( a_searchedId == static_cast< WORD>( i->m_id))
        {
            pFoundItem = i;
            break;
        }
    }

    return pFoundItem;
}

void thToolbarItemList::Add( thString a_text)
{
    Insert( static_cast< uint32_t>( m_items.size()), a_text);
}

void thToolbarItemList::Insert( uint32_t a_index, thString a_text)
{
    TH_ENTER_FUNCTION;

    if ( a_index > m_items.size())
    {
        a_index = static_cast< uint32_t>( m_items.size());
    }

    const bool separator = ( 0 == a_text.compare( TEXT( "-")));
    thToolbarItem * newToolbar = new thToolbarItem( m_parent, static_cast< int>( a_index), separator);

    if ( newToolbar)
    {
        MSG_SUCCESS( TEXT( "Toolbar item created with id=%d"), newToolbar->m_id);
        m_items.insert( m_items.begin() + static_cast< int>( a_index), newToolbar);
        LastIndex = static_cast< int>( m_items.size()) - 1;
        if ( false == separator)
        {
            newToolbar->Text = a_text;
        }
    }

    TH_LEAVE_FUNCTION;
}

void thToolbarItemList::Remove( uint32_t a_index)
{
    TH_ENTER_FUNCTION;

    if ( a_index < m_items.size())
    {
        SendMessage( m_parent.GetHandle(), TB_DELETEBUTTON, static_cast< WPARAM>( a_index), 0);
        delete m_items.at( a_index);
        m_items.erase( m_items.begin() + static_cast< int>( a_index));
        LastIndex = static_cast< int>( m_items.size()) - 1;
    }

    TH_LEAVE_FUNCTION;
}

size_t thToolbarItemList::Size()
{
    return this->m_items.size();
}

thToolbarItem * const thToolbarItemList::operator[]( uint32_t a_index)
{
    TH_ENTER_FUNCTION;

    thToolbarItem * p = nullptr;

    if ( a_index < m_items.size())
    {
        if ( m_items.at( a_index))
        {
            p = m_items.at( a_index);
        }
    }

    TH_LEAVE_FUNCTION;
    return p;
}
