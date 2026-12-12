#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thStatusBar()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thStatusBar bar( &form);
    CHECK( bar.GetHandle() != NULL);

    bar.SetParts( { 120, 240, -1 });
    CHECK( 3 == bar.GetPartCount());

    bar.SetText( 0, TEXT( "Ready"));
    bar.SetText( 1, TEXT( "INS"));
    bar.SetText( 2, TEXT( "Ln 1"));
    CHECK( bar.GetText( 0) == TEXT( "Ready"));
    CHECK( bar.GetText( 1) == TEXT( "INS"));
    CHECK( bar.GetText( 2) == TEXT( "Ln 1"));

    const int oldY = bar.Y;
    const int oldW = bar.Width;
    form.Width = 500;
    form.Height = 380;
    thTestPump::Drain();
    CHECK( bar.Y > oldY);
    CHECK( bar.Width > oldW);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
