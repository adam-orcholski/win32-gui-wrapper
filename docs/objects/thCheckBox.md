# thCheckBox

![thCheckBox](../images/thCheckBox.svg)

```cpp
thCheckBox * box = new thCheckBox(form, 10, 10);
box->Text = L"Enable";
box->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| You use | How |
|---------|-----|
| `Text` | Caption |
| `Font` | Inherited |
| `OnClick` | Toggled |

There is no `Checked` get/set yet; `BS_AUTOCHECKBOX` still flips the box on click.
