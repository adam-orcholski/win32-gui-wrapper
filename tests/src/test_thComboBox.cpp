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
    CHECK( thComboBox::eStyle::list == combo.GetStyle());
    CHECK( CBS_DROPDOWNLIST == ( GetWindowLongPtr( combo.GetHandle(), GWL_STYLE) & CBS_DROPDOWNLIST));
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

    thComboBox editable( &form, 10, 80, thComboBox::eStyle::dropdown);
    CHECK( thComboBox::eStyle::dropdown == editable.GetStyle());
    editable.Items.Add( TEXT( "typed"));
    editable.Text = TEXT( "hello");
    CHECK( static_cast< thString>( editable.Text) == TEXT( "hello"));

    thComboBox simple( &form, 10, 150, thComboBox::eStyle::simple);
    CHECK( thComboBox::eStyle::simple == simple.GetStyle());
    simple.Items.Add( TEXT( "a"));
    CHECK( 1 == simple.Items.GetCount());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
