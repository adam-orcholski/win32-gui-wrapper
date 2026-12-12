#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thCheckBox()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thCheckBox box( &form, 10, 10);
    CHECK( box.GetHandle() != NULL);
    CHECK( false == box.GetChecked());

    box.SetChecked( true);
    CHECK( box.GetChecked());
    box.SetChecked( false);
    CHECK( false == box.GetChecked());

    bool clicked = false;
    box.OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    const WORD id = static_cast< WORD>( GetWindowLongPtr( box.GetHandle(), GWLP_ID));
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( id, BN_CLICKED), reinterpret_cast< LPARAM>( box.GetHandle()));
    thTestPump::Drain();
    CHECK( clicked);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
