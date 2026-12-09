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
    memo.ScrollDown();
    thTestPump::Drain();
}
