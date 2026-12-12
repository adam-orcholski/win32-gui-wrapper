# thAcceleratorTable

![thAcceleratorTable](../images/thAcceleratorTable.svg)

Keyboard accelerator table built from a C++ `ACCEL` array (`CreateAcceleratorTable`). No `.rc` resource is required.

```cpp
ACCEL accels[] = {
    { FVIRTKEY | FCONTROL, 'S', static_cast<WORD>(GetMenuItemID(menu->m_hMenuHandle, 0)) },
};
app.Accelerators = thAcceleratorTable(accels, 1);
```

Assign the table to `thWin32App::Accelerators`. `Run` calls `TranslateAccelerator` on the active root window before MDI and dialog translation.

| API | Description |
|---------|-----|
| `thAcceleratorTable(ACCEL *, count)` | Create from entries (`FVIRTKEY`, `FCONTROL`, `FALT`, `FSHIFT`) |
| `GetHandle()` | Native `HACCEL`, or `NULL` if empty |
| `GetCount()` | Number of entries |
| `Destroy()` | `DestroyAcceleratorTable`; the destructor also destroys |

Move-only. `cmd` is the menu or command id posted as `WM_COMMAND`.
