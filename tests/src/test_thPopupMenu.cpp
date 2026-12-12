#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thPopupMenu()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thPopupMenu popup;
    popup.Items.Add( TEXT( "Copy"));
    popup.Items.Add( TEXT( "Paste"));
    CHECK( 2 == popup.Items.Size());
    CHECK( popup.m_hMenuHandle != NULL);

    bool clicked = false;
    popup.Items[ 0]->OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    const UINT id = GetMenuItemID( popup.m_hMenuHandle, 0);
    form.PopupMenu = &popup;
    SendMessage( form.GetHandle(), WM_COMMAND, MAKEWPARAM( id, 0), 0);
    thTestPump::Drain();
    CHECK( clicked);

    form.PopupMenu = nullptr;
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
