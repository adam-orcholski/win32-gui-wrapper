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

    const LONG_PTR style = GetWindowLongPtr( edit.GetHandle(), GWL_STYLE);
    CHECK( 0 != ( style & ES_AUTOHSCROLL));

    CHECK( false == edit.GetReadOnly());
    edit.SetReadOnly( true);
    CHECK( edit.GetReadOnly());
    edit.SetReadOnly( false);
    CHECK( false == edit.GetReadOnly());

    CHECK( false == edit.GetPassword());
    edit.SetPassword( true);
    CHECK( edit.GetPassword());
    edit.SetPassword( false);
    CHECK( false == edit.GetPassword());

    edit.SetMaxLength( 5);
    CHECK( 5 == edit.GetMaxLength());

    edit.SetSelection( 1, 4);
    uint32_t selStart = 0;
    uint32_t selEnd = 0;
    edit.GetSelection( selStart, selEnd);
    CHECK( 1 == selStart);
    CHECK( 4 == selEnd);

    edit.SetCaretPosition( 5);

    bool key = false;
    UINT vk = 0;
    edit.OnKeyDown = [ &]( thObject *, thKeyEvent info) -> thResult_t
    {
        key = true;
        vk = info.virtualKey;
        return 0;
    };

    SendMessage( edit.GetHandle(), WM_KEYDOWN, 'A', 0);
    thTestPump::Drain();
    CHECK( key);
    CHECK( 'A' == vk);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
