# thRadioButton

![thRadioButton](../images/thRadioButton.svg)

```cpp
thRadioButton * a = new thRadioButton(form, 10, 10);
a->Text = L"Option A";
a->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Text` | Caption |
| `Font` | Inherited |
| `OnClick` | Selected |

No `Checked` property yet. Auto-radio unchecks siblings that share the same parent.
