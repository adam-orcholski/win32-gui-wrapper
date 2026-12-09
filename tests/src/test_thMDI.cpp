#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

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
    }

    CHECK( form.GetMDIClientHandle() == client.GetHandle());
}
