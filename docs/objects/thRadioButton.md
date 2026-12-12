# thRadioButton

![thRadioButton](../images/thRadioButton.svg)

```cpp
thRadioButton * a = new thRadioButton(form, 10, 10);
thRadioButton * b = new thRadioButton(form, 10, 34);
a->Text = L"Option A";
b->Text = L"Option B";
a->SetChecked(true);
a->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| API | Description |
|---------|-----|
| `Text` | Caption |
| `Font` | Inherited |
| `OnClick` | Selected |
| `GetChecked` / `SetChecked` | Check state (`BM_GETCHECK` / `BM_SETCHECK`) |
