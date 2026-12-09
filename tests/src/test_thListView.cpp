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
    view.SetView( thListView::eViewType_t::view_details);
    thTestPump::Drain();
}
