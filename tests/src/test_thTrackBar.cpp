#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thTrackBar()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thTrackBar bar( &form, 10, 10);
    CHECK( bar.GetHandle() != NULL);

    CHECK( 0 == bar.GetMin());
    CHECK( 100 == bar.GetMax());
    CHECK( 0 == bar.GetPosition());

    bar.SetRange( 5, 50);
    CHECK( 5 == bar.GetMin());
    CHECK( 50 == bar.GetMax());

    bar.SetPosition( 20);
    CHECK( 20 == bar.GetPosition());

    bool changed = false;
    bar.OnChange = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        changed = true;
        return 0;
    };

    SendMessage(
        form.GetHandle(),
        WM_HSCROLL,
        MAKEWPARAM( TB_THUMBPOSITION, 0),
        reinterpret_cast< LPARAM>( bar.GetHandle()));
    thTestPump::Drain();
    CHECK( changed);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
