# Getting started

## Requirements

- Windows, Visual Studio (solution `Win32_gui_wrapper.sln`) or CMake
- C++17
- Link: `Win32_gui.lib`, `Comctl32.lib`. For `thRichEdit` also `SciLexer.lib`. For `thStringGrid` also SimpleGrid sources / `uxtheme.lib`. CMake: `find_package(win32-gui-wrapper)` from `cmake/` (see [`cmake/README.md`](../cmake/README.md)); Scintilla and SimpleGrid come from `external/`.

Set an example project as Startup Project before F5. Log volume is `TH_DEBUG_LEVEL` in `thConfig.h` (`0` Windows subsystem, `1` console messages, `2` enter/leave traces).

## Minimal window

```cpp
#include "thWin32App.h"

int main()
{
    thWin32App app;

    thForm * form = new thForm();
    form->Width = 300;
    form->Height = 200;
    form->Text = TEXT("Application Example");

    form->OnDestroy = [](thObject *, thEventParams_t)
    {
        return static_cast<thResult_t>(1); // quit the loop
    };

    form->Show();
    int code = app.Run();

    delete form;
    return code;
}
```

## Events

Click and most other callbacks are `std::function<thResult_t(thObject * sender, thEventParams_t info)>`. Key and mouse use typed payloads.

```cpp
button->OnClick = [](thObject * sender, thEventParams_t)
{
    // sender is the button
    return 0;
};

edit->OnKeyDown = [](thObject *, thKeyEvent key)
{
    UINT vk = key.virtualKey;
    return 0;
};
```

`thEventParams_t` still carries raw `msg`, `wParam`, `lParam`. `thKeyEvent` / `thMouseEvent` add `virtualKey` or `x`/`y` and keep `native` for the original message. Returning non-zero from `thForm::OnDestroy` posts `WM_QUIT`. `app.Accelerators` is a `thAcceleratorTable` built from an `ACCEL` array. `app.OnIdle` is optional; return `0` from it to wait for the next message.

Assignment such as `form->Width = 400` keeps the C++ Builder style. `form->Width.Ok()` is true when the last set succeeded; `LastError()` is the Win32 error when it failed.

## Parent, position, size

Most controls: `new thButton(parent, x, y)` then set `Width` / `Height` / `Text`.

- `thForm` and `thMDIChild` `Width` / `Height` are **client** size.
- Child controls `Width` / `Height` are **outer** window size.

`Anchors` keep a child stuck to parent edges on resize (`Left`/`Top` default true; `Right`/`Bottom` default false).

## Examples

| Project | Path |
|---------|------|
| Basic components (MDI, menus, list, combo, toolbar, status bar) | `example/basic_components` |
| Calculator | `example/calculator` |
| Notepad (open/save, `thRichEdit`, syntax coloring) | `example/notepad` |
| Empty template built from sources (no Scintilla/grid) | `example/solution_template` |
| Automated tests (Layer A + hidden Layer B) | `tests/` — see [tests/README.md](../tests/README.md) |

## Next

- [Common settings](common-settings.md) on every window
- [Object catalog](objects/README.md) — picture, short sample, and typical API per class
- [Architecture](architecture.md)
