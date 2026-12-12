#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thRadioButton()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thRadioButton a( &form, 10, 10);
    thRadioButton b( &form, 10, 40);
    CHECK( a.GetHandle() != NULL);
    CHECK( b.GetHandle() != NULL);
    CHECK( false == a.GetChecked());
    CHECK( false == b.GetChecked());

    a.SetChecked( true);
    CHECK( a.GetChecked());

    bool clicked = false;
    b.OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    const WORD id = static_cast< WORD>( GetWindowLongPtr( b.GetHandle(), GWLP_ID));
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( id, BN_CLICKED), reinterpret_cast< LPARAM>( b.GetHandle()));
    thTestPump::Drain();
    CHECK( clicked);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
