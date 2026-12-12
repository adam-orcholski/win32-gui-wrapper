# thPopupMenu

![thPopupMenu](../images/thPopupMenu.svg)

Context menu. Same items as [thMenu](thMenu.md).

```cpp
thPopupMenu * popup = new thPopupMenu();
popup->Items.Add(L"Copy");
popup->Items.Add(L"Paste");
popup->Items[0]->OnClick = [](thObject *, thEventParams_t) { return 0; };
form->PopupMenu = popup;
```

| API | Description |
|---------|-----|
| `Items.Add` / `OnClick` | Caption and pick |
| `Items.Remove` / `SetEnabled` / `SetChecked` | Same as [thMenu](thMenu.md) |
| `window->PopupMenu` | Right-click on that window |
| `Show(window, point)` | Show at a point |
