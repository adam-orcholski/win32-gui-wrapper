#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thDialogs()
{
    CHECK( thMessageBox::eButtons::ok != thMessageBox::eButtons::yesNo);
    CHECK( thMessageBox::eResult::ok != thMessageBox::eResult::cancel);

    const thColor red = thColor::FromRgb( 255, 0, 0);
    CHECK( 255 == red.R());
    CHECK( 0 == red.G());
    CHECK( 0 == red.B());
    CHECK( RGB( 255, 0, 0) == red.Native());
    CHECK( red == thColor( RGB( 255, 0, 0)));
    CHECK( red != thColor::FromRgb( 0, 255, 0));

    thSaveDialog save;
    CHECK( 0 == save.Filter.GetCount());
    CHECK( save.FileName.empty());

    thDialogFilterItem all( TEXT( "All Files"), TEXT( "*.*"));
    thDialogFilterItem txt( TEXT( "Text"), TEXT( "*.txt"));
    save.Filter.Add( all);
    save.Filter.Add( txt);
    CHECK( 2 == save.Filter.GetCount());
    CHECK( save.Filter[ 0].Name == TEXT( "All Files"));
    CHECK( save.Filter[ 1].Filter == TEXT( "*.txt"));
    save.Filter.Remove( 0);
    CHECK( 1 == save.Filter.GetCount());

    thForm form( nullptr, 0, 0);
    form.Width = 300;
    form.Height = 200;

    thFontDialog fontDlg;
    fontDlg.FaceName = TEXT( "Arial");
    fontDlg.Size = 12;
    fontDlg.ApplyTo( &form);
    CHECK( fontDlg.FaceName == TEXT( "Arial"));
    CHECK( 12 == fontDlg.Size);

    thColorDialog colorDlg;
    colorDlg.Color = thColor::FromRgb( 1, 2, 3);
    CHECK( 1 == colorDlg.Color.R());
    CHECK( 2 == colorDlg.Color.G());
    CHECK( 3 == colorDlg.Color.B());
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
