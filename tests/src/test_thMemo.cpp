#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thMemo()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thMemo memo( &form, 10, 10);
    CHECK( memo.GetHandle() != NULL);
    memo.Width = 200;
    memo.Height = 80;

    memo.Text = TEXT( "line1\r\nline2\r\nline3\r\nline4");
    CHECK( static_cast< thString>( memo.Text).size() > 0);

    CHECK( false == memo.GetReadOnly());
    memo.SetReadOnly( true);
    CHECK( memo.GetReadOnly());
    memo.SetReadOnly( false);

    memo.SetMaxLength( 40);
    CHECK( 40 == memo.GetMaxLength());

    memo.SetSelection( 0, 5);
    uint32_t selStart = 0;
    uint32_t selEnd = 0;
    memo.GetSelection( selStart, selEnd);
    CHECK( 0 == selStart);
    CHECK( 5 == selEnd);

    bool key = false;
    memo.OnKeyDown = [ &]( thObject *, thKeyEvent) -> thResult_t
    {
        key = true;
        return 0;
    };
    SendMessage( memo.GetHandle(), WM_KEYDOWN, 'A', 0);
    thTestPump::Drain();
    CHECK( key);

    memo.ScrollDown();
    thTestPump::Drain();
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
