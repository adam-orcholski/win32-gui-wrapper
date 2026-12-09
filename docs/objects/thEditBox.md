# thEditBox

![thEditBox](../images/thEditBox.svg)

Single-line edit.

```cpp
thEditBox * edit = new thEditBox(form, 10, 10);
edit->Text = L"";
edit->OnKeyDown = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Text` | Contents |
| `Font` | Inherited |
| `SetCaretPosition(n)` | Move caret |
| `OnKeyDown` | Key press — **not wired** today (`WM_KEYDOWN` is compiled out) |
