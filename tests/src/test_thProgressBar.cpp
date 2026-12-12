#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thProgressBar()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thProgressBar bar( &form, 10, 10);
    CHECK( bar.GetHandle() != NULL);

    CHECK( 0 == bar.GetMin());
    CHECK( 100 == bar.GetMax());
    CHECK( 0 == bar.GetPosition());
    CHECK( false == bar.GetMarquee());

    bar.SetRange( 10, 200);
    CHECK( 10 == bar.GetMin());
    CHECK( 200 == bar.GetMax());

    bar.SetPosition( 50);
    CHECK( 50 == bar.GetPosition());

    bar.SetPosition( 200);
    CHECK( 200 == bar.GetPosition());

    bar.SetMarquee( true);
    CHECK( true == bar.GetMarquee());
    thTestPump::Drain();

    bar.SetMarquee( false);
    CHECK( false == bar.GetMarquee());
    bar.SetPosition( 75);
    CHECK( 75 == bar.GetPosition());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
