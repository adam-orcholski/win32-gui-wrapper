# thToolbar

![thToolbar](../images/thToolbar.svg)

```cpp
thToolbar * bar = new thToolbar(form, 0, 0);
bar->Items.Add(L"Open");
bar->Items.Add(L"-");
bar->Items.Add(L"Save");
bar->Items[0]->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| API | Description |
|---------|-----|
| `Items.Add(text)` | Button caption; `L"-"` is a separator |
| `Items.Insert(index, text)` | Insert a button |
| `Items.Remove(index)` | Delete a button |
| `item->Text` | Change caption |
| `item->OnClick` | Button press |
| `item->SetEnabled` / `GetEnabled` | Enable state |
| `item->SetChecked` / `GetChecked` | Toggle state |
| `item->SetImageIndex` / `GetImageIndex` | Image from the attached list |
| `SetImageList` | `thImageList` of button images |
