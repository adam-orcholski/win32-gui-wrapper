# thWindow

![thWindow](../images/thWindow.svg)

Base for every HWND control. Application code constructs a subclass (`thForm`, `thButton`, …).

```cpp
thButton * button = new thButton(form, 10, 10);
button->Text = L"OK";
button->Width = 80;
button->Height = 24;
button->Font.SetName(L"Calibri");
button->Show();
```

See [common settings](../common-settings.md): `Text`, size, position, `Font`, show/hide, `OnDestroy`.
