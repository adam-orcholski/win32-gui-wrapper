# thColorDialog

![thColorDialog](../images/thColorDialog.svg)

Modal `ChooseColor` picker. Result is a `thColor`.

```cpp
thColorDialog dlg;
dlg.Color = thColor::FromRgb(32, 74, 135);
if (dlg.Show(form)) {
    thColor c = dlg.Color;
}
```

| API | Description |
|---------|-----|
| `Color` | Input and result (`thColor`) |
| `Show(parent)` | Modal; `true` if OK |
