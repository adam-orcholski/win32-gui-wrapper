#include "check.h"

#include "thCommonDialog.h"

void test_thDialogFilter()
{
    thOpenDialog dialog;
    CHECK( dialog.Filter.GetCount() == 0);

    thDialogFilterItem all( TEXT( "All Files"), TEXT( "*.*"));
    thDialogFilterItem cpp( TEXT( "C++"), TEXT( "*.cpp;*.h"));
    dialog.Filter.Add( all);
    dialog.Filter.Add( cpp);

    CHECK( dialog.Filter.GetCount() == 2);
    CHECK( dialog.Filter[ 0].Name == TEXT( "All Files"));
    CHECK( dialog.Filter[ 0].Filter == TEXT( "*.*"));
    CHECK( dialog.Filter[ 1].Name == TEXT( "C++"));

    dialog.Filter.Remove( 0);
    CHECK( dialog.Filter.GetCount() == 1);
    CHECK( dialog.Filter[ 0].Name == TEXT( "C++"));

    dialog.Filter.Remove( -1);
    dialog.Filter.Remove( 40);
    CHECK( dialog.Filter.GetCount() == 1);
}
