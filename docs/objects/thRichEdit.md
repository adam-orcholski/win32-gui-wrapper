# thRichEdit

![thRichEdit](../images/thRichEdit.svg)

Scintilla editor wrapper. The native control class is `Scintilla`; the C++ type is `thRichEdit`. Default lexer is C++. Link `SciLexer.lib`.

```cpp
thRichEdit * edit = new thRichEdit(form, 0, 0);
edit->Width = 400;
edit->Height = 240;
edit->Text = L"int main() {}";
thString body = edit->GetText();
edit->SetReadOnly(true);
```

| API | Description |
|---------|-----|
| `Text` | Set buffer (`SCI_SETTEXT`) |
| `GetText()` | Read buffer (`SCI_GETTEXT`) |
| `SetLexer` / `GetLexer` | `eLexer::cpp` or `eLexer::none`. Lexer change keeps current styles. |
| `SetTheme` / `GetTheme` | VS Code Dark+ or Light+ syntax colors. Default is `eTheme::dark`. |
| `SetStyle` / `GetStyle` | Foreground, background, size, bold, italic, font for a Scintilla style id (`StyleId`) |
| `CopyDefaultStyleToAll` | Copy `StyleId::Default` onto every style (`SCI_STYLECLEARALL`) |
| `SetCaretColor` / `GetCaretColor` | Caret color |
| `SetReadOnly` / `GetReadOnly` | `SCI_SETREADONLY` |
| `Undo` / `Redo` / `CanUndo` / `CanRedo` | Undo stack |
| `Cut` / `Copy` / `Paste` / `Clear` / `SelectAll` | Clipboard and selection |
| `CanPaste` | Clipboard has text Scintilla can paste |
| `GetModified` / `SetSavePoint` / `EmptyUndoBuffer` | Dirty flag after load or save |
