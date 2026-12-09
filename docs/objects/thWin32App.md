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
| `Run()` | Pump messages until quit |
| `Terminate(code)` | `PostQuitMessage` |

Quit from the main form: `OnDestroy` returning non-zero.
