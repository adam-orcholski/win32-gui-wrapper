# thSaveDialog

![thSaveDialog](../images/thSaveDialog.svg)

Modal save-file dialog. Same filter helper as `thOpenDialog`.

```cpp
thSaveDialog dlg;
dlg.Filter.Add(thDialogFilterItem(L"Text", L"*.txt"));
if (dlg.Show(form)) {
    thString path = dlg.FileName;
}
```

| API | Description |
|---------|-----|
| `Filter.Add(thDialogFilterItem(name, pattern))` | File types |
| `Show(parent)` | Modal; `true` if OK |
| `FileName` | Path after OK |
