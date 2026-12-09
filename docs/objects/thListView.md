# thListView

![thListView](../images/thListView.svg)

Report (details) view.

```cpp
thListView * view = new thListView(form, 10, 10);
view->Columns.Add(L"Name");
view->Items.Add(L"readme.txt");
view->Items[0].SubItems[1].SetText(L"2 KB");
view->SetView(thListView::eViewType_t::view_details);
```

| You use | How |
|---------|-----|
| `Columns.Add` | Header caption |
| `Items.Add` | Row text (column 0) |
| `Items[i].SetText` / `SubItems[c].SetText` | Cell text |
| `SetView(...)` | details / icon / list / tile |
| `Font` | Inherited |

No select/double-click callbacks yet.
