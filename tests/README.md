# Tests

Console target `win32_gui_tests`. Layer A (no HWND) runs on any Windows agent.

## Build and run

Open `Win32_gui_wrapper.sln`, build configuration **Debug|x64** (or Release), then:

```
x64\Debug\win32_gui_tests.exe
```

Exit code `0` means every check passed.

## Layout

| File | Covers |
|------|--------|
| `src/test_thString.cpp` | `WStringToString` / `StringToWString` |
| `src/test_thObject.cpp` | ID pool starts at `ID_POOL_START` and increments |
| `src/test_thItemList.cpp` | `thItemList` / `thItemList2` Add, index, Remove (including out of range) |
| `src/test_thFile.cpp` | temp file write/read/size/close; failed open |
| `src/test_thDialogFilter.cpp` | `thOpenDialog::Filter` list |

Layer B (hidden forms and control events) is not in this target yet. Do not call `thWin32App::Run()` from tests.

GitHub Actions builds the solution (Debug and Release x64) and runs this executable on Debug x64.
