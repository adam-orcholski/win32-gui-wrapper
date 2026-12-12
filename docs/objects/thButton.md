# thButton

![thButton](../images/thButton.svg)

Push button.

```cpp
thButton * button = new thButton(form, 10, 10);
button->Text = L"OK";
button->Width = 80;
button->OnClick = [](thObject *, thEventParams_t) { return 0; };
```

| API | Description |
|---------|-----|
| `Text` | Caption |
| `Font` | Inherited |
| `OnClick` | Button press (`BN_CLICKED`) |
