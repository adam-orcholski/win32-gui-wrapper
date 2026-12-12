#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thTooltip()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thButton button( &form, 10, 10);
    button.Text = TEXT( "Save");

    thTooltip tip( &form);
    CHECK( tip.GetHandle() != NULL);

    tip.AddTool( &button, TEXT( "Saves the file"));
    CHECK( 1 == SendMessage( tip.GetHandle(), TTM_GETTOOLCOUNT, 0, 0));
    CHECK( tip.GetText( &button) == TEXT( "Saves the file"));

    tip.SetText( &button, TEXT( "Write to disk"));
    CHECK( tip.GetText( &button) == TEXT( "Write to disk"));

    tip.AddTool( &button, TEXT( "Overwrite"));
    CHECK( 1 == SendMessage( tip.GetHandle(), TTM_GETTOOLCOUNT, 0, 0));
    CHECK( tip.GetText( &button) == TEXT( "Overwrite"));

    thLabel label( &form, 10, 50);
    label.Text = TEXT( "Name");
    tip.AddTool( &label, TEXT( "Field caption"));
    CHECK( 2 == SendMessage( tip.GetHandle(), TTM_GETTOOLCOUNT, 0, 0));

    tip.RemoveTool( &button);
    CHECK( 1 == SendMessage( tip.GetHandle(), TTM_GETTOOLCOUNT, 0, 0));
    CHECK( tip.GetText( &label) == TEXT( "Field caption"));
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
