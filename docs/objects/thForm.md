# thForm

![thForm](../images/thForm.svg)

Top-level window.

```cpp
thForm * form = new thForm();
form->Text = L"My app";
form->Width = 800;
form->Height = 600;
form->X = 50;
form->Y = 50;
form->SetMenu(menu);
form->OnDestroy = [](thObject *, thEventParams_t) { return 1; };
form->Show();
```

| API | Description |
|---------|-----|
| `Text` | Title bar caption |
| `Width` / `Height` | Client size |
| `Font` | Default font for the window |
| `Resizable` | `form->Resizable = false` |
| `SetMenu(thMenu *)` | Menu bar |
| `GetMDIClientHandle()` | HWND of the form's MDI client, or `NULL` |
| `OnClose` | User hits the X |
| `OnContextMenu` | Right-click (`thMouseEvent`) |
| `OnDestroy` | Return non-zero to quit `Run()` |
