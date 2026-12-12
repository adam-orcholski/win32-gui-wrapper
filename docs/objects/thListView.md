# thListView

![thListView](../images/thListView.svg)

Report (details) view.

```cpp
thListView * view = new thListView(form, 10, 10);
view->Columns.Add(L"Name");
view->Columns.Add(L"Size");
view->Items.Add(L"readme.txt");
view->Items[0].SubItems[1].SetText(L"2 KB");
view->SetView(thListView::eViewType_t::view_details);
view->OnItemSelect = [](thObject *, thEventParams_t) { return 0; };
```

| API | Description |
|---------|-----|
| `Columns.Add` | Header caption |
| `Items.Add` | Row text (column 0) |
| `Items[i].SetText` / `GetText` | Column 0 text |
| `SubItems[c].SetText` / `GetText` | Other columns |
| `SetView(...)` | details / icon / list / tile |
| `SetImageList` | `thImageList` (smallicon / normal / state) |
| `Items[i].SetImageIndex` / `GetImageIndex` | Row icon |
| `OnItemSelect` | Row became selected |
| `OnDoubleClick` | Double-click a row |
| `Font` | Inherited |
