#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thTreeView()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thTreeView tree( &form, 10, 10);
    CHECK( tree.GetHandle() != NULL);
    tree.Width = 220;
    tree.Height = 160;

    thTreeViewNode * root = tree.Add( TEXT( "Root"));
    CHECK( root != nullptr);
    thTreeViewNode * child = root->Add( TEXT( "Child"));
    CHECK( child != nullptr);
    CHECK( 2 == tree.GetCount());
    CHECK( root->GetText() == TEXT( "Root"));
    CHECK( child->GetText() == TEXT( "Child"));

    child->SetText( TEXT( "Child-renamed"));
    CHECK( child->GetText() == TEXT( "Child-renamed"));

    bool selected = false;
    tree.OnSelect = [ &]( thObject *, thEventParams_t) -> thResult_t
    {
        selected = true;
        return 0;
    };

    NMTREEVIEW nm{};
    nm.hdr.hwndFrom = tree.GetHandle();
    nm.hdr.idFrom = static_cast< UINT_PTR>( GetWindowLongPtr( tree.GetHandle(), GWLP_ID));
    nm.hdr.code = TVN_SELCHANGED;
    SendMessage( form.GetHandle(), WM_NOTIFY, nm.hdr.idFrom, reinterpret_cast< LPARAM>( &nm));
    thTestPump::Drain();
    CHECK( selected);

    thImageList images( 16, 16);
    tree.SetImageList( &images);
    tree.SetImageList( nullptr);

    tree.Remove( child);
    CHECK( 1 == tree.GetCount());
    tree.Remove( root);
    CHECK( 0 == tree.GetCount());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
