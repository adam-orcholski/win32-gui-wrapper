# Tests

Console target `win32_gui_tests`. Layer A (no HWND) and Layer B (hidden forms) both run in this process. Tests omit `thWin32App::Run()`.

## Build and run

Open `Win32_gui_wrapper.sln`, build configuration **Debug|x64** (or Release), then:

```
x64\Debug\win32_gui_tests.exe
```

Exit code `0` means every check passed.

## Layout

Layer A:

| File | Covers |
|------|--------|
| `src/test_thString.cpp` | `WStringToString` / `StringToWString` |
| `src/test_thObject.cpp` | ID pool starts at `ID_POOL_START` and increments |
| `src/test_thItemList.cpp` | `thItemList` / `thItemList2` Add, index, Remove (including out of range) |
| `src/test_thFile.cpp` | temp file write/read/size/close; failed open |
| `src/test_thDialogFilter.cpp` | `thOpenDialog::Filter` list |

Layer B (hidden `thForm`, `thTestPump::Drain`):

| File | Covers |
|------|--------|
| `src/test_thForm.cpp` | create, client size, `Text`, Show/Hide, `ClearMenu`, `Constraints`, `OnDestroy` quit |
| `src/test_thButton.cpp` | `Text`, `OnClick`, `DefaultPushStyle` |
| `src/test_thCheckBox.cpp` | `GetChecked` / `SetChecked`, `OnClick` |
| `src/test_thRadioButton.cpp` | two radios, `OnClick` |
| `src/test_thLabel.cpp` | `Text` get/set |
| `src/test_thEditBox.cpp` | `Text`, caret, `OnKeyDown`, read-only, password, max length, selection |
| `src/test_thMemo.cpp` | multiline text, `ScrollDown`, read-only, max length, selection, `OnKeyDown` |
| `src/test_thComboBox.cpp` | items Add/Remove/index/GetText, `eStyle` list/dropdown/simple |
| `src/test_thListBox.cpp` | items, `OnSelectionChange`, multi-select |
| `src/test_thListView.cpp` | columns, items, `GetText`, `OnItemSelect`, `OnDoubleClick` |
| `src/test_thMenu.cpp` | items, `WM_COMMAND` click, enable/check/remove |
| `src/test_thPopupMenu.cpp` | create, command routing |
| `src/test_thToolbar.cpp` | items, click, insert/remove, separator, enable/check, image index |
| `src/test_thStatusBar.cpp` | parts, text, bottom/right anchors |
| `src/test_thTooltip.cpp` | `AddTool` / `SetText` / `GetText` / `RemoveTool` |
| `src/test_thImageList.cpp` | `AddIcon` / `AddBitmap`, attach to list-view and toolbar |
| `src/test_thGroupBox.cpp` | caption; children parented to the form |
| `src/test_thAnchors.cpp` | right stretch, top-unanchored Y |
| `src/test_thMDI.cpp` | client + child, cascade/tile |
| `src/test_lifetime.cpp` | `unique_ptr` reset destroys HWND |

GitHub Actions builds the solution (Debug and Release x64) and runs this executable on Debug x64.
