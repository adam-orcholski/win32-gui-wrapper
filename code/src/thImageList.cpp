#include "thImageList.h"

#define CLASS_NAME TEXT("thImageList")
#define MAX_NUMBER_OF_DIGITS_FOR_INDEX 6

uint32_t thImageList::u32Index = 1;

thImageList::thImageList( int a_cx, int a_cy)
    :
    m_hListHandle( NULL),
    m_cx( a_cx > 0 ? a_cx : 24),
    m_cy( a_cy > 0 ? a_cy : 24)
{
    TH_ENTER_FUNCTION;

    m_hListHandle = ImageList_Create( m_cx, m_cy, ILC_MASK | ILC_COLOR32, 4, 4);

    if ( NULL != m_hListHandle)
    {
        TCHAR szNameIndex[ MAX_NUMBER_OF_DIGITS_FOR_INDEX] = { 0 };

        if ( -1 == _stprintf_s( szNameIndex, MAX_NUMBER_OF_DIGITS_FOR_INDEX, TEXT( "%d"), u32Index))
        {
            MSG_ERROR( TEXT( "CRITICAL_ERROR - window index buffer overflow"));
        }
        else
        {
            this->m_name += thString( szNameIndex);
        }
        u32Index++;
        MSG_SUCCESS( TEXT( "Created new Image List: %s with ID=%d"), this->m_name.c_str(), this->m_id);
    }
    else
    {
        MSG_ERROR( TEXT( "ImageList_Create failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thImageList::~thImageList()
{
    TH_ENTER_FUNCTION;

    if ( m_hListHandle)
    {
        if ( FALSE == ImageList_Destroy( m_hListHandle))
        {
            MSG_ERROR( TEXT( "ImageList_Destroy failed with error = 0x%X"), GetLastError());
        }
        m_hListHandle = NULL;
    }

    TH_LEAVE_FUNCTION;
}

int thImageList::AddIcon( HICON a_icon)
{
    if (( NULL == m_hListHandle) || ( NULL == a_icon))
    {
        return -1;
    }

    return ImageList_AddIcon( m_hListHandle, a_icon);
}

int thImageList::AddBitmap( HBITMAP a_bitmap, COLORREF a_mask)
{
    if (( NULL == m_hListHandle) || ( NULL == a_bitmap))
    {
        return -1;
    }

    if ( CLR_NONE == a_mask)
    {
        return ImageList_Add( m_hListHandle, a_bitmap, NULL);
    }

    return ImageList_AddMasked( m_hListHandle, a_bitmap, a_mask);
}

int thImageList::GetCount() const
{
    if ( NULL == m_hListHandle)
    {
        return 0;
    }

    return ImageList_GetImageCount( m_hListHandle);
}

HIMAGELIST thImageList::GetHandle() const
{
    return m_hListHandle;
}
