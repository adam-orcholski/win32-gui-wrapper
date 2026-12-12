#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thWin32App()
{
    thAcceleratorTable empty;
    CHECK( NULL == empty.GetHandle());
    CHECK( 0 == empty.GetCount());

    ACCEL entry{};
    entry.fVirt = FVIRTKEY | FCONTROL;
    entry.key = 'S';
    entry.cmd = 1001;

    thAcceleratorTable table( &entry, 1);
    CHECK( NULL != table.GetHandle());
    CHECK( 1 == table.GetCount());

    ACCEL copy{};
    CHECK( 1 == CopyAcceleratorTable( table.GetHandle(), &copy, 1));
    CHECK( 'S' == copy.key);
    CHECK( 1001 == copy.cmd);
    CHECK(( FVIRTKEY | FCONTROL) == ( copy.fVirt & ( FVIRTKEY | FCONTROL)));

    thForm form( nullptr, 0, 0);
    form.Width = 300;
    form.Height = 200;

    MSG key{};
    key.hwnd = form.GetHandle();
    key.message = WM_KEYDOWN;
    key.wParam = 'S';
    key.lParam = 1;
    CHECK( 0 == TranslateAccelerator( form.GetHandle(), table.GetHandle(), &key));

    thWin32App app;
    app.Accelerators = thAcceleratorTable( &entry, 1);
    CHECK( NULL != app.Accelerators.GetHandle());
    CHECK( 1 == app.Accelerators.GetCount());

    thTestPump::Drain();

    int idle_calls = 0;
    app.OnIdle = [ &]() -> int
    {
        ++idle_calls;
        if ( form.GetHandle())
        {
            form.Destroy();
        }
        app.Terminate( 42);
        return 0;
    };

    const int rc = app.Run();
    CHECK( 42 == rc);
    CHECK( idle_calls >= 1);
    CHECK( NULL == form.GetHandle());
    thTestPump::Drain();
}
