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
    CHECK( 400 == static_cast< int>( form.Width));
    CHECK( 300 == static_cast< int>( form.Height));

    RECT client{};
    GetClientRect( form.GetHandle(), &client);
    CHECK( 400 == client.right - client.left);
    CHECK( 300 == client.bottom - client.top);

    form.Text = TEXT( "Layer B form");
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
    MINMAXINFO info{};
    SendMessage( form.GetHandle(), WM_GETMINMAXINFO, 0, reinterpret_cast< LPARAM>( &info));
    CHECK( info.ptMinTrackSize.x >= 220);
    CHECK( info.ptMinTrackSize.y >= 160);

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
