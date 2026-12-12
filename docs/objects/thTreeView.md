# thTreeView

![thTreeView](../images/thTreeView.svg)

Tree of nodes (`SysTreeView32`). Optional image list.

```cpp
thTreeView * tree = new thTreeView(form, 10, 10);
thTreeViewNode * root = tree->Add(L"Root");
root->Add(L"Child");
tree->OnSelect = onSelect;
```

| API | Description |
|---------|-----|
| `Add(text)` | Root node |
| `node->Add(text)` | Child node |
| `SetText` / `GetText` | Node caption |
| `Remove(node)` | Node and descendants |
| `GetSelected()` | Current node |
| `SetImageList` | Optional `thImageList` |
| `OnSelect` | Selection changed |
