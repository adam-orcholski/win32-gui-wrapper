# thMenu

![thMenu](../images/thMenu.svg)

Menu bar. Attach with `form->SetMenu(menu)`.

```cpp
thMenu * menu = new thMenu();
menu->Items.Add(L"&File");
menu->Items.Add(L"&Help");
menu->Items[0]->OnClick = [](thObject *, thEventParams_t) { return 0; };
menu->Items[1]->SetEnabled(true);
form->SetMenu(menu);
```

| API | Description |
|---------|-----|
| `Items.Add(text)` | Item caption; `L"-"` is a separator |
| `Items.Remove(index)` | Delete an item |
| `item->Text` | Change caption |
| `item->SubMenu = otherMenu` | Nested menu |
| `item->OnClick` | Menu pick |
| `item->SetEnabled` / `GetEnabled` | Enable state |
| `item->SetChecked` / `GetChecked` | Check mark |
