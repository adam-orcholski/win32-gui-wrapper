#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thLabel()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thLabel label( &form, 10, 10);
    CHECK( label.GetHandle() != NULL);

    label.Text = TEXT( "Name:");
    CHECK( static_cast< thString>( label.Text) == TEXT( "Name:"));
    label.Text = TEXT( "Value");
    CHECK( static_cast< thString>( label.Text) == TEXT( "Value"));
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
