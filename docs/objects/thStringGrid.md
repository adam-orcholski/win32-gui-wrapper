# thStringGrid

![thStringGrid](../images/thStringGrid.svg)

SimpleGrid wrapper. The native control class is `SimpleGridCtl`; the C++ type is `thStringGrid`. Constructor starts at 4 columns × 16 rows with editing off. Cell indices are 0-based data cells (headers are not counted). Link `uxtheme.lib`.

```cpp
thStringGrid * grid = new thStringGrid(form, 10, 10);
grid->Width = 300;
grid->Height = 200;
grid->SetCell(0, 0, L"hello");
thString value = grid->GetCell(0, 0);
grid->SetColumnCount(5);
grid->SetRowCount(20);
```

| API | Description |
|---------|-----|
| `GetColumnCount` / `GetRowCount` | Data columns and rows |
| `SetColumnCount` / `SetRowCount` | Grow only |
| `AddColumn(header)` / `AddRow()` | Append |
| `GetCell` / `SetCell` | Text in a data cell |
| `SetEditEnabled` / `GetEditEnabled` | In-place editing |

`SetColumnCount` / `SetRowCount` log an error when the new size is smaller than the current size.
