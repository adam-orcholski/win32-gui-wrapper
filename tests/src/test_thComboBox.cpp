#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thComboBox()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thComboBox combo( &form, 10, 10);
    CHECK( combo.GetHandle() != NULL);
    CHECK( 0 == combo.Items.GetCount());

    combo.Items.Add( TEXT( "alpha"));
    combo.Items.Add( TEXT( "beta"));
    combo.Items.Add( TEXT( "gamma"));
    CHECK( 3 == combo.Items.GetCount());
    CHECK( combo.Items[ 0].GetText() == TEXT( "alpha"));

    combo.Items.SetItemIndex( 1);
    CHECK( 1 == combo.Items.ItemIndex());
    CHECK( combo.Items[ 1].GetText() == TEXT( "beta"));

    combo.Items.Remove( 0);
    CHECK( 2 == combo.Items.GetCount());
}
