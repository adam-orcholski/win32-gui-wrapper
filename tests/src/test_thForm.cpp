#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thForm()
{
    thForm form( nullptr, 40, 40);
    CHECK( form.GetHandle() != NULL);
    CHECK( IsWindow( form.GetHandle()));

    form.Width = 400;
    form.Height = 300;
    CHECK( form.Width.Ok());
    CHECK( form.Height.Ok());
    CHECK( 400 == static_cast< int>( form.Width));
    CHECK( 300 == static_cast< int>( form.Height));

    RECT client{};
    GetClientRect( form.GetHandle(), &client);
    CHECK( 400 == client.right - client.left);
    CHECK( 300 == client.bottom - client.top);

    form.Text = TEXT( "Layer B form");
    CHECK( form.Text.Ok());
    CHECK( static_cast< thString>( form.Text) == TEXT( "Layer B form"));

    CHECK( FALSE == IsWindowVisible( form.GetHandle()));
    form.Show();
    thTestPump::Drain();
    CHECK( IsWindowVisible( form.GetHandle()));
    form.Hide();
    thTestPump::Drain();
    CHECK( FALSE == IsWindowVisible( form.GetHandle()));

    form.ClearMenu();

    form.Constraints.MinWidth = 220;
    form.Constraints.MinHeight = 160;
    form.Constraints.MaxWidth = 500;
    form.Constraints.MaxHeight = 400;
    MINMAXINFO info{};
    SendMessage( form.GetHandle(), WM_GETMINMAXINFO, 0, reinterpret_cast< LPARAM>( &info));
    CHECK( info.ptMinTrackSize.x >= 220);
    CHECK( info.ptMinTrackSize.y >= 160);

    const DWORD style = static_cast< DWORD>( GetWindowLongPtr( form.GetHandle(), GWL_STYLE));
    const DWORD exStyle = static_cast< DWORD>( GetWindowLongPtr( form.GetHandle(), GWL_EXSTYLE));
    const BOOL hasMenu = GetMenu( form.GetHandle()) ? TRUE : FALSE;
    RECT rcMax = { 0, 0, 500, 400 };
    AdjustWindowRectEx( &rcMax, style, hasMenu, exStyle);
    CHECK( info.ptMaxTrackSize.x == ( rcMax.right - rcMax.left));
    CHECK( info.ptMaxTrackSize.y == ( rcMax.bottom - rcMax.top));

    int ctx_x = 0;
    int ctx_y = 0;
    form.OnContextMenu = [ &]( thObject *, thMouseEvent info) -> thResult_t
    {
        ctx_x = info.x;
        ctx_y = info.y;
        return 1;
    };
    SendMessage( form.GetHandle(), WM_CONTEXTMENU, 0, MAKELPARAM( 12, 34));
    thTestPump::Drain();
    CHECK( 12 == ctx_x);
    CHECK( 34 == ctx_y);

    thTestPump::ResetQuit();
    form.OnDestroy = []( thObject *, thEventParams_t) -> thResult_t
    {
        return 7;
    };
    DestroyWindow( form.GetHandle());
    thTestPump::Drain();
    CHECK( thTestPump::quitPosted);
    CHECK( 7 == thTestPump::quitCode);
    thTestPump::ResetQuit();
}
