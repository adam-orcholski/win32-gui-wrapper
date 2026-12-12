#include "thTreeView.h"
#include "thImageList.h"

#include <algorithm>

#define CLASS_NAME TEXT( "thTreeView")
#define WIN32_CLASS_NAME WC_TREEVIEW
#define DEFAULT_TEXT TEXT( "")

#define DEFAULT_WIDTH  200
#define DEFAULT_HEIGHT 180

int thTreeView::m_indexPool = 1;

LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thTreeViewNode::thTreeViewNode( thTreeView & a_tree, HTREEITEM a_handle)
    :
    m_tree( a_tree),
    m_handle( a_handle)
{
}

thTreeViewNode * thTreeViewNode::Add( const thString & a_text)
{
    return this->m_tree.insertNode( a_text, this->m_handle);
}

void thTreeViewNode::SetText( const thString & a_text)
{
    thString text = a_text;
    TVITEM item = { 0 };
    item.mask = TVIF_HANDLE | TVIF_TEXT;
    item.hItem = this->m_handle;
    item.pszText = const_cast< LPTSTR>( text.c_str());
    TreeView_SetItem( this->m_tree.GetHandle(), &item);
}

thString thTreeViewNode::GetText() const
{
    std::vector< TCHAR> buffer( 256);

    for ( ;;)
    {
        TVITEM item = { 0 };
        item.mask = TVIF_HANDLE | TVIF_TEXT;
        item.hItem = this->m_handle;
        item.pszText = buffer.data();
        item.cchTextMax = static_cast< int>( buffer.size());

        if ( FALSE == TreeView_GetItem( this->m_tree.GetHandle(), &item))
        {
            return thString();
        }

        const size_t length = _tcslen( buffer.data());

        if ( length + 1 < buffer.size())
        {
            return thString( buffer.data());
        }

        buffer.resize( buffer.size() * 2);
    }
}

void thTreeViewNode::SetImageIndex( int a_index)
{
    TVITEM item = { 0 };
    item.mask = TVIF_HANDLE | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
    item.hItem = this->m_handle;
    item.iImage = a_index;
    item.iSelectedImage = a_index;
    TreeView_SetItem( this->m_tree.GetHandle(), &item);
}

thTreeView::thTreeView( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;
    INITCOMMONCONTROLSEX iccx = { 0 };

    iccx.dwSize = sizeof( INITCOMMONCONTROLSEX);
    iccx.dwICC = ICC_TREEVIEW_CLASSES;

    if ( FALSE == InitCommonControlsEx( &iccx))
    {
        MSG_ERROR( TEXT( "InitCommonControlsEx ICC_TREEVIEW_CLASSES failed with error = 0x%X"), GetLastError());
    }

    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle =     WS_EX_CLIENTEDGE;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_VISIBLE | WS_CHILD | WS_TABSTOP | TVS_HASLINES | TVS_HASBUTTONS | TVS_LINESATROOT | TVS_SHOWSELALWAYS;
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

int thTreeView::getDebugIndex()
{
    int debugIndex = this->m_indexPool;
    this->m_indexPool++;
    return debugIndex;
}

thTreeViewNode * thTreeView::insertNode( const thString & a_text, HTREEITEM a_parent)
{
    thString text = a_text;
    TVINSERTSTRUCT insert = { 0 };
    insert.hParent = a_parent;
    insert.hInsertAfter = TVI_LAST;
    insert.item.mask = TVIF_TEXT;
    insert.item.pszText = const_cast< LPTSTR>( text.c_str());

    const HTREEITEM handle = TreeView_InsertItem( this->m_hWinHandle, &insert);

    if ( NULL == handle)
    {
        return nullptr;
    }

    this->m_nodes.push_back( std::make_unique< thTreeViewNode>( *this, handle));
    return this->m_nodes.back().get();
}

thTreeViewNode * thTreeView::findNode( HTREEITEM a_handle) const
{
    for ( const auto & node : this->m_nodes)
    {
        if ( node && node->m_handle == a_handle)
        {
            return node.get();
        }
    }

    return nullptr;
}

void thTreeView::collectHandles( HTREEITEM a_item, std::vector< HTREEITEM> & a_out) const
{
    HTREEITEM child = TreeView_GetChild( this->m_hWinHandle, a_item);

    while ( child)
    {
        this->collectHandles( child, a_out);
        child = TreeView_GetNextSibling( this->m_hWinHandle, child);
    }

    a_out.push_back( a_item);
}

thTreeViewNode * thTreeView::Add( const thString & a_text)
{
    return this->insertNode( a_text, TVI_ROOT);
}

void thTreeView::Remove( thTreeViewNode * a_node)
{
    if ( nullptr == a_node)
    {
        return;
    }

    std::vector< HTREEITEM> doomed;
    this->collectHandles( a_node->m_handle, doomed);
    TreeView_DeleteItem( this->m_hWinHandle, a_node->m_handle);

    this->m_nodes.erase(
        std::remove_if(
            this->m_nodes.begin(),
            this->m_nodes.end(),
            [ &]( const std::unique_ptr< thTreeViewNode> & node)
            {
                return node && std::find( doomed.begin(), doomed.end(), node->m_handle) != doomed.end();
            }),
        this->m_nodes.end());
}

int thTreeView::GetCount() const
{
    return static_cast< int>( TreeView_GetCount( this->m_hWinHandle));
}

thTreeViewNode * thTreeView::GetSelected() const
{
    return this->findNode( TreeView_GetSelection( this->m_hWinHandle));
}

void thTreeView::SetImageList( thImageList * a_list)
{
    TreeView_SetImageList( this->m_hWinHandle, a_list ? a_list->GetHandle() : NULL, TVSIL_NORMAL);
}

LRESULT thTreeView::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    return 0;
}

LRESULT thTreeView::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    const NMHDR * const header = reinterpret_cast< NMHDR *>( a_lParam);

    if ( header && TVN_SELCHANGED == header->code && OnSelect)
    {
        OnSelect( this, { a_uMsg, a_wParam, a_lParam });
    }

    return 0;
}
