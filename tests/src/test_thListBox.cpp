#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thListBox()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thListBox list( &form, 10, 10);
    CHECK( list.GetHandle() != NULL);
    list.Width = 160;
    list.Height = 80;

    list.Items.Add( TEXT( "one"));
    list.Items.Add( TEXT( "two"));
    list.Items.Add( TEXT( "three"));
    CHECK( 3 == list.Items.GetCount());
    CHECK( list.Items[ 1].GetText() == TEXT( "two"));

    list.Items.SetItemIndex( 2);
    CHECK( 2 == list.Items.ItemIndex());

    bool changed = false;
    list.OnSelectionChange = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        changed = true;
        return 0;
    };

    const WORD id = static_cast< WORD>( GetWindowLongPtr( list.GetHandle(), GWLP_ID));
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( id, LBN_SELCHANGE), reinterpret_cast< LPARAM>( list.GetHandle()));
    thTestPump::Drain();
    CHECK( changed);

    list.Items.Remove( 0);
    CHECK( 2 == list.Items.GetCount());

    CHECK( thListBox::eSelectMode::single == list.GetSelectMode());

    thListBox multi( &form, 180, 10, thListBox::eSelectMode::multiple);
    multi.Width = 160;
    multi.Height = 80;
    CHECK( thListBox::eSelectMode::multiple == multi.GetSelectMode());
    multi.Items.Add( TEXT( "a"));
    multi.Items.Add( TEXT( "b"));
    multi.Items.Add( TEXT( "c"));
    multi.SetSelected( 0, true);
    multi.SetSelected( 2, true);
    CHECK( multi.GetSelected( 0));
    CHECK( false == multi.GetSelected( 1));
    CHECK( multi.GetSelected( 2));
    CHECK( 2 == multi.GetSelectedCount());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
