#pragma once
#include "thObject.h"

class thImageList : public thObject
{
private:
    static uint32_t     u32Index;
    HIMAGELIST          m_hListHandle;
    int                 m_cx;
    int                 m_cy;

public:
                        thImageList( int a_cx = 24, int a_cy = 24);
                        ~thImageList();

    int                 AddIcon( HICON a_icon);
    int                 AddBitmap( HBITMAP a_bitmap, COLORREF a_mask = CLR_DEFAULT);
    int                 GetCount() const;
    HIMAGELIST          GetHandle() const;
};
