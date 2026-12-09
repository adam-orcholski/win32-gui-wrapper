# thMDIChild

![thMDIChild](../images/thMDIChild.svg)

Document window inside an [thMDIClient](thMDIClient.md).

```cpp
thMDIChild * child = new thMDIChild(mdiClient, 0, 0);
child->Text = L"Untitled";
child->Width = 320;
child->Height = 240;
child->OnClose = [](thObject *, thEventParams_t) { return 0; };
```

| API | Description |
|---------|-----|
| `Text` | Caption |
| `Width` / `Height` | Client size |
| `OnClose` | User closes the child |
