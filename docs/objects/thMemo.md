# thMemo

![thMemo](../images/thMemo.svg)

Multiline edit.

```cpp
thMemo * memo = new thMemo(form, 10, 10);
memo->Text = L"line1\r\nline2";
memo->SetReadOnly(false);
memo->OnKeyDown = [](thObject *, thKeyEvent) { return 0; };
memo->ScrollDown();
```

| API | Description |
|---------|-----|
| `Text` | Full text |
| `Font` | Inherited |
| `ScrollDown()` | Jump to the bottom |
| `SetReadOnly` / `GetReadOnly` | Prevent typing |
| `SetMaxLength` / `GetMaxLength` | Limit text length |
| `SetSelection` / `GetSelection` | Selected range |
| `OnKeyDown` | Key press (`thKeyEvent`) |
