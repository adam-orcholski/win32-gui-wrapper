# thRichEdit

![thRichEdit](../images/thRichEdit.svg)

Scintilla editor (not native Rich Edit). C++ lexer is applied in the constructor.

```cpp
thRichEdit * edit = new thRichEdit(form, 0, 0);
edit->Width = 400;
edit->Height = 240;
edit->Text = L"int main() {}";
```

| API | Description |
|---------|-----|
| `Text` | Buffer |
| `Font` | Inherited (Scintilla styles may override) |
