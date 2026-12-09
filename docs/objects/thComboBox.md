# thComboBox

![thComboBox](../images/thComboBox.svg)

Default is a dropdown list (not editable). Pass `eStyle` in the constructor to change it; the type is fixed at create.

```cpp
thComboBox * combo = new thComboBox(form, 10, 10); // eStyle::list
combo->Items.Add(L"One");
combo->Items.SetItemIndex(0);
combo->OnSelectChange = [](thObject *, thEventParams_t) { return 0; };

thComboBox * edit = new thComboBox(form, 10, 40, thComboBox::eStyle::dropdown);
```

| API | Description |
|---------|-----|
| ctor `eStyle` | `list` (default), `dropdown` (editable), `simple` |
| `GetStyle()` | Style used at create |
| `Items.Add` / `Remove` | Fill the list |
| `Items.SetItemIndex` / `ItemIndex` | Selection |
| `Items[i].GetText()` | Item caption |
| `OnSelectChange` | User picked an item |
| `Font` | Inherited |
