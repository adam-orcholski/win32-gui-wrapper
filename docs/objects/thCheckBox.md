# thCheckBox

![thCheckBox](../images/thCheckBox.svg)

```cpp
thCheckBox * box = new thCheckBox(form, 10, 10);
box->Text = L"Enable";
box->SetChecked(true);
box->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Text` | Caption |
| `Font` | Inherited |
| `OnClick` | Toggled |
| `GetChecked` / `SetChecked` | Check state (`BM_GETCHECK` / `BM_SETCHECK`) |
