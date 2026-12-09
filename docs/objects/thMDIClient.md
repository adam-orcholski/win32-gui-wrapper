# thMDIClient

![thMDIClient](../images/thMDIClient.svg)

MDI client area inside a `thForm`. Parent MDI children to this.

```cpp
thMDIClient * mdi = new thMDIClient(form, 0, 0);
mdi->Width = form->Width;
mdi->Height = form->Height;
mdi->Anchors.Right = true;
mdi->Anchors.Bottom = true;
mdi->Cascade();
```

| API | Description |
|---------|-----|
| `Cascade()` / `TileHorizontal()` / `TileVertical()` | Arrange children |
| `ArrangeIcons()` | Minimized icons |
| size / `Anchors` | Fill the form |

One `MDICLIENT` per `thForm`. A second `thMDIClient` on the same form logs an error and leaves the first client attached. Destroying the client clears `thForm::GetMDIClientHandle()`.

