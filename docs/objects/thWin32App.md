# thWin32App

![thWin32App](../images/thWin32App.svg)

Application message loop. Include `thWin32App.h`.

```cpp
#include "thWin32App.h"

int main()
{
    thWin32App app;
    thForm * form = new thForm();
    form->Text = L"My app";
    form->OnDestroy = [](thObject *, thEventParams_t) { return 1; };
    form->Show();
    return app.Run();
}
```

| API | Description |
|---------|-----|
| `Run()` | Pump messages until quit. Returns the quit `wParam`, or `-1` if `GetMessage` fails |
| `Terminate(code)` | `PostQuitMessage` |
| `Accelerators` | `thAcceleratorTable` used by `TranslateAccelerator` |
| `OnIdle` | Optional `std::function<int()>`. When set, `Run` uses `PeekMessage`. Return `0` to `WaitMessage`; non-zero keeps idling |

Quit from the main form: `OnDestroy` returning non-zero.

Forms register themselves with a static list on `thWin32App` so `IsDialogMessage` works even when no `thWin32App` instance exists (tests). `TranslateMDISysAccel` uses each form's MDI client handle.
