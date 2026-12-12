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
