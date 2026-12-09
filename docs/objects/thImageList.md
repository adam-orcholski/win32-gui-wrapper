# thImageList

![thImageList](../images/thImageList.svg)

Shared icon/bitmap list. Keep the list alive while a list-view or toolbar uses it.

```cpp
thImageList * icons = new thImageList(16, 16);
icons->AddIcon(LoadIcon(NULL, IDI_APPLICATION));
toolbar->SetImageList(icons);
view->SetImageList(icons);
```

| You use | How |
|---------|-----|
| `thImageList(cx, cy)` | Size of each image (default 24×24) |
| `AddIcon(HICON)` | Append an icon; returns index |
| `AddBitmap(HBITMAP, mask)` | Append a bitmap; returns index |
| `GetCount()` | Number of images |
| `toolbar->SetImageList` / `view->SetImageList` | Attach |
