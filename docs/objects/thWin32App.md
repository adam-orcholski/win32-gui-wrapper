# thWin32App

![thWin32App](../images/thWin32App.svg)

Application message loop. Include `thWin32App.h`.

```cpp
thWin32App app;
form->Show();
app.Run();
```

| You use | How |
|---------|-----|
| `Run()` | Pump messages until quit |
| `Terminate(code)` | `PostQuitMessage` |

Quit from the main form: `OnDestroy` returning non-zero.
