#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thTabControl()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thTabControl tabs( &form, 10, 10);
    CHECK( tabs.GetHandle() != NULL);
    tabs.Width = 280;
    tabs.Height = 180;

    thTabPage * page0 = tabs.AddPage( TEXT( "One"));
    thTabPage * page1 = tabs.AddPage( TEXT( "Two"));
    CHECK( page0 != nullptr);
    CHECK( page1 != nullptr);
    CHECK( 2 == tabs.GetPageCount());
    CHECK( 0 == tabs.GetCurrentPage());
    CHECK( tabs.GetPage( 0) == page0);
    CHECK( tabs.GetPage( 1) == page1);

    thButton button( page0, 8, 8);
    CHECK( button.GetHandle() != NULL);
    CHECK( GetParent( button.GetHandle()) == page0->GetHandle());

    bool clicked = false;
    button.OnClick = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        clicked = true;
        return 0;
    };

    const WORD id = static_cast< WORD>( GetWindowLongPtr( button.GetHandle(), GWLP_ID));
    SendMessage( page0->GetHandle(), WM_COMMAND, MAKEWPARAM( id, BN_CLICKED), reinterpret_cast< LPARAM>( button.GetHandle()));
    thTestPump::Drain();
    CHECK( clicked);

    tabs.SetCurrentPage( 1);
    CHECK( 1 == tabs.GetCurrentPage());
    CHECK( 0 == ( GetWindowLongPtr( page0->GetHandle(), GWL_STYLE) & WS_VISIBLE));
    CHECK( 0 != ( GetWindowLongPtr( page1->GetHandle(), GWL_STYLE) & WS_VISIBLE));

    bool changed = false;
    tabs.OnChange = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        changed = true;
        return 0;
    };

    NMHDR nm{};
    nm.hwndFrom = tabs.GetHandle();
    nm.idFrom = static_cast< UINT_PTR>( GetWindowLongPtr( tabs.GetHandle(), GWLP_ID));
    nm.code = TCN_SELCHANGE;
    SendMessage( form.GetHandle(), WM_NOTIFY, nm.idFrom, reinterpret_cast< LPARAM>( &nm));
    thTestPump::Drain();
    CHECK( changed);

    tabs.RemovePage( 1);
    CHECK( 1 == tabs.GetPageCount());
    CHECK( tabs.GetPage( 0) == page0);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
