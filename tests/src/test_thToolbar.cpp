#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thToolbar()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thToolbar toolbar( &form);
    CHECK( toolbar.GetHandle() != NULL);

    toolbar.Items.Add( TEXT( "One"));
    toolbar.Items.Add( TEXT( "Two"));
    CHECK( 2 == toolbar.Items.Size());
    CHECK( toolbar.Items[ 0] != nullptr);

    bool clicked = false;
    toolbar.Items[ 0]->OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    TBBUTTON button{};
    CHECK( SendMessage( toolbar.GetHandle(), TB_GETBUTTON, 0, reinterpret_cast< LPARAM>( &button)));
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( button.idCommand, 0), reinterpret_cast< LPARAM>( toolbar.GetHandle()));
    thTestPump::Drain();
    CHECK( clicked);
}
