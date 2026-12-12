#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thRichEdit()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thRichEdit edit( &form, 10, 10);
    CHECK( edit.GetHandle() != NULL);
    CHECK( IsWindow( edit.GetHandle()));

    CHECK( thRichEdit::eLexer::cpp == edit.GetLexer());
    CHECK( thRichEdit::eTheme::dark == edit.GetTheme());
    CHECK( RGB( 0x1E, 0x1E, 0x1E) == edit.GetStyle( thRichEdit::StyleId::Default).Background);
    CHECK( RGB( 0xD4, 0xD4, 0xD4) == edit.GetStyle( thRichEdit::StyleId::Default).Foreground);

    edit.SetTheme( thRichEdit::eTheme::light);
    CHECK( thRichEdit::eTheme::light == edit.GetTheme());
    CHECK( RGB( 0xFF, 0xFF, 0xFF) == edit.GetStyle( thRichEdit::StyleId::Default).Background);
    CHECK( RGB( 0x00, 0x00, 0x00) == edit.GetStyle( thRichEdit::StyleId::Default).Foreground);

    edit.SetTheme( thRichEdit::eTheme::dark);
    CHECK( thRichEdit::eTheme::dark == edit.GetTheme());
    CHECK( RGB( 0x1E, 0x1E, 0x1E) == edit.GetStyle( thRichEdit::StyleId::Default).Background);

    edit.Text = TEXT( "int main() { return 0; }");
    thTestPump::Drain();
    CHECK( edit.GetText() == TEXT( "int main() { return 0; }"));

    CHECK( false == edit.GetReadOnly());
    edit.SetReadOnly( true);
    CHECK( edit.GetReadOnly());
    edit.SetReadOnly( false);
    CHECK( false == edit.GetReadOnly());

    edit.SetLexer( thRichEdit::eLexer::none);
    CHECK( thRichEdit::eLexer::none == edit.GetLexer());
    edit.SetLexer( thRichEdit::eLexer::cpp);
    CHECK( thRichEdit::eLexer::cpp == edit.GetLexer());

    thRichEdit::StyleSettings style;
    style.Foreground = RGB( 1, 2, 3);
    style.Background = RGB( 4, 5, 6);
    style.Size = 12;
    style.Bold = true;
    style.Italic = true;
    style.Font = TEXT( "Consolas");
    edit.SetStyle( thRichEdit::StyleId::Default, style);
    const thRichEdit::StyleSettings got = edit.GetStyle( thRichEdit::StyleId::Default);
    CHECK( RGB( 1, 2, 3) == got.Foreground);
    CHECK( RGB( 4, 5, 6) == got.Background);
    CHECK( 12 == got.Size);
    CHECK( got.Bold);
    CHECK( got.Italic);
    CHECK( got.Font == TEXT( "Consolas"));

    edit.SetCaretColor( RGB( 9, 8, 7));
    CHECK( RGB( 9, 8, 7) == edit.GetCaretColor());

    edit.SetLexer( thRichEdit::eLexer::none);
    edit.SetLexer( thRichEdit::eLexer::cpp);
    CHECK( RGB( 1, 2, 3) == edit.GetStyle( thRichEdit::StyleId::Default).Foreground);

    edit.SetSavePoint();
    CHECK( false == edit.GetModified());
    edit.Text = TEXT( "int x = 1;");
    thTestPump::Drain();
    CHECK( edit.GetModified());
    edit.SetSavePoint();
    CHECK( false == edit.GetModified());
    edit.EmptyUndoBuffer();
    CHECK( false == edit.CanUndo());
    edit.SelectAll();
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
