# thListBox

![thListBox](../images/thListBox.svg)

```cpp
thListBox * list = new thListBox(form, 10, 10);
list->Items.Add(L"One");
list->OnSelectionChange = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Items.Add` / `Remove` | Fill the list |
| `Items.SetItemIndex` / `ItemIndex` | Selection |
| `Items[i].GetText()` | Item caption |
| `OnSelectionChange` | Selection changed |
| `OnDoubleClicked` | Double-click |
| `Font` | Inherited |

`LBS_NOTIFY` is missing on create, so callbacks often do not fire yet.
