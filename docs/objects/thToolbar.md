# thToolbar

![thToolbar](../images/thToolbar.svg)

```cpp
thToolbar * bar = new thToolbar(form, 0, 0);
bar->Items.Add(L"Open");
bar->Items[0]->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Items.Add(text)` | Button caption |
| `item->Text` | Change caption |
| `item->OnClick` | Button press |
