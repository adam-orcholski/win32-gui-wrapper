#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

namespace
{
    HBITMAP makeSolidBitmap( int cx, int cy, COLORREF color)
    {
        HDC screen = GetDC( NULL);
        HDC mem = CreateCompatibleDC( screen);
        HBITMAP bmp = CreateCompatibleBitmap( screen, cx, cy);
        HGDIOBJ old = SelectObject( mem, bmp);
        RECT rc{ 0, 0, cx, cy };
        HBRUSH brush = CreateSolidBrush( color);
        FillRect( mem, &rc, brush);
        DeleteObject( brush);
        SelectObject( mem, old);
        DeleteDC( mem);
        ReleaseDC( NULL, screen);
        return bmp;
    }
}

void test_thImageList()
{
    thImageList icons( 16, 16);
    CHECK( icons.GetHandle() != NULL);
    CHECK( 0 == icons.GetCount());

    HICON appIcon = LoadIcon( NULL, IDI_APPLICATION);
    CHECK( appIcon != NULL);
    CHECK( 0 == icons.AddIcon( appIcon));
    CHECK( 1 == icons.GetCount());

    HBITMAP bmp = makeSolidBitmap( 16, 16, RGB( 255, 0, 0));
    CHECK( bmp != NULL);
    CHECK( 1 == icons.AddBitmap( bmp, RGB( 0, 0, 0)));
    CHECK( 2 == icons.GetCount());
    DeleteObject( bmp);

    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thListView view( &form, 10, 40);
    view.Width = 200;
    view.Height = 100;
    view.SetImageList( &icons, thListView::eImageList::smallicon);
    CHECK( ListView_GetImageList( view.GetHandle(), LVSIL_SMALL) == icons.GetHandle());

    view.Items.Add( TEXT( "row"));
    view.Items[ 0].SetImageIndex( 0);
    CHECK( 0 == view.Items[ 0].GetImageIndex());

    thToolbar toolbar( &form);
    toolbar.SetImageList( &icons);
    CHECK( reinterpret_cast< HIMAGELIST>( SendMessage( toolbar.GetHandle(), TB_GETIMAGELIST, 0, 0)) == icons.GetHandle());

    view.SetImageList( nullptr);
    toolbar.SetImageList( nullptr);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
