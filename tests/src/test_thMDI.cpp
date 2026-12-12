#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

#include <memory>

void test_thMDI()
{
    thForm form( nullptr, 0, 0);
    form.Width = 500;
    form.Height = 400;

    thMDIClient client( &form, 0, 0);
    CHECK( client.GetHandle() != NULL);
    client.Width = 480;
    client.Height = 360;

    thMDIChild child( &client, 10, 10);
    CHECK( child.GetHandle() != NULL);
    CHECK( IsWindow( child.GetHandle()));

    client.Cascade();
    client.TileHorizontal();
    client.TileVertical();
    thTestPump::Drain();
    CHECK( IsWindow( child.GetHandle()));

    CHECK( form.GetMDIClientHandle() == client.GetHandle());

    {
        thMDIClient second( &form, 0, 0);
        CHECK( form.GetMDIClientHandle() == client.GetHandle());
        CHECK( second.GetHandle() != client.GetHandle());
        if ( second.GetHandle())
        {
            second.Destroy();
        }
        thTestPump::Drain();
    }

    CHECK( form.GetMDIClientHandle() == client.GetHandle());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}

void test_thMDI_closeChild()
{
    thForm form( nullptr, 0, 0);
    form.Width = 500;
    form.Height = 400;

    thMDIClient client( &form, 0, 0);
    client.Width = 480;
    client.Height = 360;

    auto child = std::make_unique< thMDIChild>( &client, 10, 10);
    auto edit = std::make_unique< thRichEdit>( child.get());
    const HWND childHwnd = child->GetHandle();
    const HWND editHwnd = edit->GetHandle();
    CHECK( childHwnd != NULL);
    CHECK( editHwnd != NULL);

    SendMessage( childHwnd, WM_CLOSE, 0, 0);
    thTestPump::Drain();

    CHECK( FALSE == IsWindow( childHwnd));
    CHECK( FALSE == IsWindow( editHwnd));
    CHECK( NULL == child->GetHandle());
    CHECK( NULL == edit->GetHandle());

    edit.reset();
    child.reset();
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}

void test_thMDI_destroyClient()
{
    thForm form( nullptr, 0, 0);
    form.Width = 500;
    form.Height = 400;

    thMDIClient client( &form, 0, 0);
    CHECK( form.GetMDIClientHandle() == client.GetHandle());

    client.Destroy();
    thTestPump::Drain();

    CHECK( NULL == client.GetHandle());
    CHECK( NULL == form.GetMDIClientHandle());

    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
