# thComboBox

![thComboBox](../images/thComboBox.svg)

Dropdown list (not editable).

```cpp
thComboBox * combo = new thComboBox(form, 10, 10);
combo->Items.Add(L"One");
combo->Items.SetItemIndex(0);
combo->OnSelectChange = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Items.Add` / `Remove` | Fill the list |
| `Items.SetItemIndex` / `ItemIndex` | Selection |
| `Items[i].GetText()` | Item caption |
| `OnSelectChange` | User picked an item |
| `Font` | Inherited |
