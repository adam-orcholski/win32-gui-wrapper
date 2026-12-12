#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thButton()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thButton button( &form, 10, 10);
    CHECK( button.GetHandle() != NULL);

    button.Text = TEXT( "Go");
    CHECK( static_cast< thString>( button.Text) == TEXT( "Go"));

    bool clicked = false;
    button.OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    const WORD id = static_cast< WORD>( GetWindowLongPtr( button.GetHandle(), GWLP_ID));
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( id, BN_CLICKED), reinterpret_cast< LPARAM>( button.GetHandle()));
    thTestPump::Drain();
    CHECK( clicked);

    CHECK( false == static_cast< bool_t>( button.DefaultPushStyle));
    button.DefaultPushStyle = true;
    CHECK( static_cast< bool_t>( button.DefaultPushStyle));
    const LONG_PTR style = GetWindowLongPtr( button.GetHandle(), GWL_STYLE);
    CHECK( 0 != ( style & BS_DEFPUSHBUTTON));
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
