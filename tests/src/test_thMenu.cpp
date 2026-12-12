#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thMenu()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thMenu menu;
    menu.Items.Add( TEXT( "File"));
    menu.Items.Add( TEXT( "Help"));
    CHECK( 2 == menu.Items.Size());

    form.SetMenu( &menu);

    bool clicked = false;
    menu.Items[ 1]->OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    const UINT id = GetMenuItemID( menu.m_hMenuHandle, 1);
    CHECK( static_cast< UINT>( -1) != id);
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( id, 0), 0);
    thTestPump::Drain();
    CHECK( clicked);

    CHECK( menu.Items[ 0]->GetEnabled());
    menu.Items[ 0]->SetEnabled( false);
    CHECK( false == menu.Items[ 0]->GetEnabled());
    menu.Items[ 0]->SetEnabled( true);
    CHECK( menu.Items[ 0]->GetEnabled());

    CHECK( false == menu.Items[ 1]->GetChecked());
    menu.Items[ 1]->SetChecked( true);
    CHECK( menu.Items[ 1]->GetChecked());
    menu.Items[ 1]->SetChecked( false);
    CHECK( false == menu.Items[ 1]->GetChecked());

    menu.Items.Add( TEXT( "Extra"));
    CHECK( 3 == menu.Items.Size());
    menu.Items.Remove( 2);
    CHECK( 2 == menu.Items.Size());
    CHECK( 2 == GetMenuItemCount( menu.m_hMenuHandle));

    form.ClearMenu();
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
