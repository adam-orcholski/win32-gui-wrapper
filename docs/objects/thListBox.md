# thListBox

![thListBox](../images/thListBox.svg)

```cpp
thListBox * list = new thListBox(form, 10, 10); // eSelectMode::single
list->Items.Add(L"One");
list->Items.SetItemIndex(0);
list->OnSelectionChange = [](thObject *, thEventParams_t) { return 0; };

thListBox * multi = new thListBox(form, 10, 120, thListBox::eSelectMode::extended);
```

| API | Description |
|---------|-----|
| `Items.Add` / `Remove` | Fill the list |
| `Items.SetItemIndex` / `ItemIndex` | Selection |
| `Items[i].GetText()` | Item caption |
| `OnSelectionChange` | Selection changed |
| `OnDoubleClicked` | Double-click |
| ctor `eSelectMode` | `single` (default), `multiple`, `extended` |
| `GetSelectMode` | Style used at create |
| `GetSelected` / `SetSelected` | Per-item selection |
| `GetSelectedCount` | How many are selected |
| `Font` | Inherited |

Selection callbacks require `LBS_NOTIFY` (set on create). Multi-select uses `LBS_MULTIPLESEL` or `LBS_EXTENDEDSEL` at create.
