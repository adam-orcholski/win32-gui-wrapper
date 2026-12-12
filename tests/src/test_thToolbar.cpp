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

    toolbar.Items.Insert( 1, TEXT( "Mid"));
    CHECK( 3 == toolbar.Items.Size());
    CHECK( toolbar.Items[ 1] != nullptr);

    toolbar.Items.Add( TEXT( "-"));
    CHECK( 4 == toolbar.Items.Size());
    CHECK( toolbar.Items[ 3]->IsSeparator());
    CHECK( 4 == SendMessage( toolbar.GetHandle(), TB_BUTTONCOUNT, 0, 0));

    toolbar.Items.Remove( 1);
    CHECK( 3 == toolbar.Items.Size());
    CHECK( 3 == SendMessage( toolbar.GetHandle(), TB_BUTTONCOUNT, 0, 0));

    toolbar.Items[ 0]->SetEnabled( false);
    CHECK( false == toolbar.Items[ 0]->GetEnabled());
    toolbar.Items[ 0]->SetEnabled( true);
    CHECK( toolbar.Items[ 0]->GetEnabled());

    toolbar.Items[ 0]->SetChecked( true);
    CHECK( toolbar.Items[ 0]->GetChecked());
    toolbar.Items[ 0]->SetChecked( false);
    CHECK( false == toolbar.Items[ 0]->GetChecked());

    thImageList icons( 16, 16);
    HICON appIcon = LoadIcon( NULL, IDI_APPLICATION);
    CHECK( 0 == icons.AddIcon( appIcon));
    toolbar.SetImageList( &icons);
    toolbar.Items[ 0]->SetImageIndex( 0);
    CHECK( 0 == toolbar.Items[ 0]->GetImageIndex());
    toolbar.SetImageList( nullptr);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
