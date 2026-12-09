#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thEditBox()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thEditBox edit( &form, 10, 10);
    CHECK( edit.GetHandle() != NULL);

    edit.Text = TEXT( "hello");
    CHECK( static_cast< thString>( edit.Text) == TEXT( "hello"));

    edit.SetCaretPosition( 5);

    bool key = false;
    edit.OnKeyDown = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        key = true;
        return 0;
    };

    SendMessage( edit.GetHandle(), WM_KEYDOWN, 'A', 0);
    thTestPump::Drain();
    CHECK( key);
}
