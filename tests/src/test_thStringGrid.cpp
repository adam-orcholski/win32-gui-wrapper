#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thStringGrid()
{
    thForm form( nullptr, 0, 0);
    form.Width = 500;
    form.Height = 400;

    thStringGrid grid( &form, 10, 10);
    CHECK( grid.GetHandle() != NULL);
    CHECK( IsWindow( grid.GetHandle()));

    CHECK( 4 == grid.GetColumnCount());
    CHECK( 16 == grid.GetRowCount());
    CHECK( false == grid.GetEditEnabled());

    grid.SetCell( 0, 0, TEXT( "hello"));
    thTestPump::Drain();
    CHECK( grid.GetCell( 0, 0) == TEXT( "hello"));

    grid.SetCell( 3, 15, TEXT( "corner"));
    CHECK( grid.GetCell( 3, 15) == TEXT( "corner"));

    grid.SetColumnCount( 5);
    CHECK( 5 == grid.GetColumnCount());
    grid.SetCell( 4, 0, TEXT( "col5"));
    CHECK( grid.GetCell( 4, 0) == TEXT( "col5"));

    grid.SetRowCount( 18);
    CHECK( 18 == grid.GetRowCount());
    grid.SetCell( 0, 17, TEXT( "row18"));
    CHECK( grid.GetCell( 0, 17) == TEXT( "row18"));

    grid.AddColumn( TEXT( "extra"));
    CHECK( 6 == grid.GetColumnCount());
    grid.AddRow();
    CHECK( 19 == grid.GetRowCount());

    grid.SetEditEnabled( true);
    CHECK( grid.GetEditEnabled());
    grid.SetEditEnabled( false);
    CHECK( false == grid.GetEditEnabled());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
