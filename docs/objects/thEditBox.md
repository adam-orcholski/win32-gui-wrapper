# thEditBox

![thEditBox](../images/thEditBox.svg)

Single-line edit.

```cpp
thEditBox * edit = new thEditBox(form, 10, 10);
edit->Text = L"";
edit->SetMaxLength(64);
edit->OnKeyDown = [](thObject *, thKeyEvent) { return 0; };
```

| API | Description |
|---------|-----|
| `Text` | Contents |
| `Font` | Inherited |
| `SetCaretPosition(n)` | Move caret |
| `SetReadOnly` / `GetReadOnly` | Prevent typing (`EM_SETREADONLY`) |
| `SetPassword` / `GetPassword` | Mask characters (`*`) |
| `SetMaxLength` / `GetMaxLength` | Limit text length |
| `SetSelection` / `GetSelection` | Selected range |
| `OnKeyDown` | Key press (`thKeyEvent`) |
