# Common settings (`thWindow`)

Every visual control inherits these. `thString` is `std::wstring` when `UNICODE` is on.

![thWindow](images/thWindow.svg)

```cpp
thButton * button = new thButton(form, 10, 10);
button->Text = L"OK";
button->Width = 80;
button->Height = 24;
button->Font.SetName(L"Calibri");
button->Font.SetSize(9);
button->Show();
```

| Setting | Typical use |
|---------|-------------|
| `Text` | Caption or control text: `w->Text = L"..."` |
| `Width` / `Height` | Size. Client size on `thForm` / `thMDIChild`; outer size on children |
| `X` / `Y` | Position (constructor also takes x, y) |
| `Font.SetName` / `Font.SetSize` | Face and point size (default Calibri 9) |
| `Show` / `Hide` | Visibility |
| `Enable` / `Disable` | Input |
| `Anchors` | `Left`/`Top` default on; set `Right`/`Bottom` to stretch with the parent |
| `PopupMenu` | Right-click menu |
| `OnContextMenu` | `thMouseEvent` (`x`, `y`); non-zero skips the popup |
| `OnDestroy` | Window gone; non-zero on a form quits `Run()` |
| `Width.Ok()` / `LastError()` | Last geometry or `Text` assignment |

`GetHandle()` returns the raw `HWND` for direct Win32 calls.
