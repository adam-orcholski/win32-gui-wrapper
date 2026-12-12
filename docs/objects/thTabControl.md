# thTabControl

![thTabControl](../images/thTabControl.svg)

Tab strip with `thTabPage` child panels. Pages parent controls; only the selected page is shown.

```cpp
thTabControl * tabs = new thTabControl(form, 10, 10);
thTabPage * page = tabs->AddPage(L"Info");
thLabel * label = new thLabel(page, 8, 8);
label->Text = L"Tab page";
tabs->OnChange = onChange;
```

| API | Description |
|---------|-----|
| `AddPage(caption)` | New `thTabPage`; returns the panel |
| `RemovePage(index)` | Delete a page |
| `GetPage(index)` / `GetPageCount()` | Pages |
| `SetCurrentPage(n)` / `GetCurrentPage()` | Selected tab |
| `OnChange` | Selection changed |
