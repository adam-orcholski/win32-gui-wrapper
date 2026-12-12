#include "thListViewItem.h"
#include "thListView.h"

#include <vector>

namespace
{
    thString listViewGetText( HWND a_hwnd, int a_item, int a_subItem)
    {
        std::vector< TCHAR> buffer( 256);

        for ( ;;)
        {
            LVITEM item{};
            item.iSubItem = a_subItem;
            item.pszText = buffer.data();
            item.cchTextMax = static_cast< int>( buffer.size());

            const int copied = static_cast< int>( SendMessage( a_hwnd, LVM_GETITEMTEXT, a_item, reinterpret_cast< LPARAM>( &item)));

            if ( copied + 1 < static_cast< int>( buffer.size()))
            {
                return thString( buffer.data());
            }

            buffer.resize( buffer.size() * 2);
        }
    }
}

thListViewItem::thListViewItem( thListView & a_Parent, const thString & a_itemText)
    :
    m_Parent( a_Parent),
    SubItems( *this),
    m_index( -1)
{
    TH_ENTER_FUNCTION;

    LVITEM lvItem = { 0 }; // columns struct: https://msdn.microsoft.com/en-us/library/windows/desktop/bb774743%28v=vs.85%29.aspx

    m_text = a_itemText;

    int dItemCount = ListView_GetItemCount( this->m_Parent.GetHandle());

    lvItem.mask = LVIF_TEXT | LVIF_IMAGE;
    lvItem.cchTextMax = static_cast< int>( m_text.size()); // buffer size
    lvItem.iItem = dItemCount; // insert new item at the end
    lvItem.iSubItem = 0; // must be 0
    lvItem.pszText = const_cast< LPTSTR>( m_text.c_str());
    lvItem.iImage = I_IMAGENONE;

    LRESULT result = ListView_InsertItem( this->m_Parent.GetHandle(), &lvItem);

    if ( -1 != result)
    {
        m_index = static_cast< int>( result);
    }
    else
    {
        MSG_ERROR( TEXT( "ListView_InsertItem failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thListView & thListViewItem::GetParent() const
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
    return this->m_Parent;
}

int thListViewItem::GetIndex() const
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
    return this->m_index;
}

void thListViewItem::SetText( const thString & a_itemText)
{
    TH_ENTER_FUNCTION;

    LVITEM lvItem = { 0 };

    m_text = a_itemText;

    lvItem.mask = LVIF_TEXT; // set text mask
    lvItem.cchTextMax = static_cast< int>( m_text.size()); // buffer size
    lvItem.iItem = m_index; // insert new item at the end
    lvItem.iSubItem = 0;
    lvItem.pszText = const_cast< LPTSTR>( m_text.c_str());

    LRESULT result = ListView_SetItem( this->m_Parent.GetHandle(), &lvItem);

    if ( TRUE == result)
    {
    }
    else
    {
        MSG_ERROR( TEXT( "ListView_SetItem failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thString thListViewItem::GetText() const
{
    return listViewGetText( m_Parent.GetHandle(), m_index, 0);
}

void thListViewItem::SetImageIndex( int a_index)
{
    LVITEM lvItem = { 0 };
    lvItem.mask = LVIF_IMAGE;
    lvItem.iItem = m_index;
    lvItem.iImage = a_index;

    if ( FALSE == ListView_SetItem( this->m_Parent.GetHandle(), &lvItem))
    {
        MSG_ERROR( TEXT( "ListView_SetItem image failed with error = 0x%X"), GetLastError());
    }
}

int thListViewItem::GetImageIndex() const
{
    LVITEM lvItem = { 0 };
    lvItem.mask = LVIF_IMAGE;
    lvItem.iItem = m_index;

    if ( FALSE == ListView_GetItem( this->m_Parent.GetHandle(), &lvItem))
    {
        return I_IMAGENONE;
    }

    return lvItem.iImage;
}

// Sub item list.
thListViewSubItemList::thListViewSubItemList( thListViewItem & a_Parent)
    :
    m_Parent( a_Parent)
{
    TH_ENTER_FUNCTION;

    TH_LEAVE_FUNCTION;
}

thListViewSubItem thListViewSubItemList::operator[]( int a_nColumn)
{
    TH_ENTER_FUNCTION;

    TH_LEAVE_FUNCTION;
    return thListViewSubItem( m_Parent, a_nColumn);
}


// Sub item definitiopns.
thListViewSubItem::thListViewSubItem( thListViewItem & a_Parent, int a_nColumn)
    :
    m_Parent{ a_Parent},
    m_nParentColumn{ a_nColumn}
{
    TH_ENTER_FUNCTION;
    
    TH_LEAVE_FUNCTION;
}


void thListViewSubItem::SetText( const thString & a_itemText)
{
    TH_ENTER_FUNCTION;

    LVITEM lvItem = { 0 };

    m_text = a_itemText;

    lvItem.mask = LVIF_TEXT; // set text mask
    lvItem.cchTextMax = static_cast< int>( m_text.size()); // buffer size
    lvItem.iItem = m_Parent.GetIndex(); //parent item index
    lvItem.iSubItem = m_nParentColumn;
    lvItem.pszText = const_cast< LPTSTR>( m_text.c_str());

    LRESULT result = ListView_SetItem( this->m_Parent.GetParent().GetHandle(), &lvItem);

    if ( TRUE == result)
    {
    }
    else
    {
        MSG_ERROR( TEXT( "ListView_SetItem failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thString thListViewSubItem::GetText() const
{
    return listViewGetText( m_Parent.GetParent().GetHandle(), m_Parent.GetIndex(), m_nParentColumn);
}