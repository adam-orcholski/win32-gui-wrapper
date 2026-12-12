#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thListView()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thListView view( &form, 10, 10);
    CHECK( view.GetHandle() != NULL);
    view.Width = 240;
    view.Height = 120;

    view.Columns.Add( TEXT( "Name"));
    view.Columns.Add( TEXT( "Value"));
    CHECK( 2 == view.Columns.GetCount());

    view.Items.Add( TEXT( "first"));
    view.Items.Add( TEXT( "second"));
    CHECK( 2 == view.Items.GetCount());
    CHECK( 0 == view.Items[ 0].GetIndex());

    view.Items[ 0].SetText( TEXT( "first-renamed"));
    view.Items[ 0].SubItems[ 1].SetText( TEXT( "100"));
    CHECK( view.Items[ 0].GetText() == TEXT( "first-renamed"));
    CHECK( view.Items[ 0].SubItems[ 1].GetText() == TEXT( "100"));
    view.SetView( thListView::eViewType_t::view_details);

    bool selected = false;
    view.OnItemSelect = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        selected = true;
        return 0;
    };

    bool dbl = false;
    view.OnDoubleClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        dbl = true;
        return 0;
    };

    ListView_SetItemState( view.GetHandle(), 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    thTestPump::Drain();
    CHECK( selected);

    NMITEMACTIVATE nm{};
    nm.hdr.hwndFrom = view.GetHandle();
    nm.hdr.idFrom = static_cast< UINT_PTR>( GetWindowLongPtr( view.GetHandle(), GWLP_ID));
    nm.hdr.code = NM_DBLCLK;
    nm.iItem = 0;
    SendMessage( form.GetHandle(), WM_NOTIFY, nm.hdr.idFrom, reinterpret_cast< LPARAM>( &nm));
    thTestPump::Drain();
    CHECK( dbl);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
