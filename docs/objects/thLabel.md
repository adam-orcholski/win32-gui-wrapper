# thLabel

![thLabel](../images/thLabel.svg)

Static text.

```cpp
thLabel * label = new thLabel(form, 10, 10);
label->Text = L"Name:";
label->Width = 80;
```

| API | Description |
|---------|-----|
| `Text` | Caption |
| `Font` | Inherited |
| `OnClick` | Optional click (`SS_NOTIFY`) |
