# thFontDialog

![thFontDialog](../images/thFontDialog.svg)

Modal `ChooseFont` picker. `ApplyTo` writes face and size onto a window font.

```cpp
thFontDialog dlg;
dlg.FaceName = L"Arial";
dlg.Size = 12;
if (dlg.Show(form)) {
    dlg.ApplyTo(form);
}
```

| API | Description |
|---------|-----|
| `FaceName` / `Size` | Input and result |
| `Color` | Font color from the picker |
| `Show(parent)` | Modal; `true` if OK |
| `ApplyTo(window)` | `Font.SetName` / `SetSize` |
