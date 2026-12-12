#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thGroupBox()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thGroupBox box( &form, 10, 10);
    CHECK( box.GetHandle() != NULL);
    box.Text = TEXT( "Options");
    CHECK( static_cast< thString>( box.Text) == TEXT( "Options"));

    // Visual frame only: children stay parented to the form.
    thCheckBox option( &form, 20, 30);
    CHECK( option.GetParent() == &form);
    CHECK( GetParent( option.GetHandle()) == form.GetHandle());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
