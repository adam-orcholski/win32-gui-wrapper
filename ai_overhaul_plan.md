# AI overhaul plan — Win32 GUI object coverage

Inventory of Win32 GUI objects versus this wrapper. Status is from headers, constructors, and examples on `feature/ai_overhaul` (from `master`).

Implementation log: [`ai_overhaul_impl.md`](ai_overhaul_impl.md).

## Status legend

| Status | Meaning |
|--------|---------|
| Wrapped | Usable C++ class; create, basic properties, and typical events work |
| Partial | Class exists and creates a control; important APIs, events, or styles are missing |
| Stub | Class or handle exists with little or no public API |
| Missing | No wrapper |

Win32 class names are the `CreateWindowEx` / common-control class, or the primary API when there is no window class.

## Application and window base

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Application / message loop | `GetMessage` / `DispatchMessage` | `thWin32App` | Wrapped | `Run`/`Terminate`, `OnIdle`, `thAcceleratorTable`. `thApplication` is unused. |
| HWND window | `CreateWindowEx` | `thWindow` | Partial | Geometry, text, font, show/hide, enable, anchors, constraints, popup menu, destroy. HWND and styles leak into public API. No Invalidate, styles as properties, or color. |
| Top-level window | custom class (`thForm`) | `thForm` | Wrapped | Caption, resize, menu, `OnClose`/`OnDestroy`, MDI client hookup. Used as the main form. |
| MDI client | `MDICLIENT` | `thMDIClient` | Wrapped | Cascade, tile, arrange icons. |
| MDI child | custom class (`thMDIChildWindow`) | `thMDIChild` | Partial | Create/close/destroy. Per-child menu is compiled out (`#if 0`). |
| Dialog box (resource / `DialogBox`) | `DIALOG` / `DialogBoxParam` | — | Missing | Forms are created dynamically, not from `.rc` dialog templates. |
| Owned / tool window | `WS_EX_TOOLWINDOW` | — | Missing | |

## User32 predefined controls

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Push button | `BUTTON` + `BS_PUSHBUTTON` | `thButton` | Wrapped | Click and BN_* events. `DefaultPushStyle`. Extra BS_* styles compiled out. |
| Check box | `BUTTON` + `BS_AUTOCHECKBOX` | `thCheckBox` | Wrapped | `GetChecked` / `SetChecked`, `OnClick`. |
| Radio button | `BUTTON` + `BS_AUTORADIOBUTTON` | `thRadioButton` | Partial | `GetChecked` / `SetChecked`, `OnClick`. No `WS_GROUP` helper. |
| Group box | `BUTTON` + `BS_GROUPBOX` | `thGroupBox` | Wrapped | Create + caption. Visual frame only; children are parented to the form. |
| Command link | `BUTTON` + `BS_COMMANDLINK` | — | Missing | Vista+. |
| Split button | `BUTTON` + `BS_SPLITBUTTON` | — | Missing | |
| Owner-drawn button | `BUTTON` + `BS_OWNERDRAW` | — | Missing | |
| Label / static text | `STATIC` | `thLabel` | Wrapped | Click/enable events. No SS_ICON, SS_BITMAP, SS_ETCHEDFRAME, or SS_NOTIFY-only variants as types. |
| Icon static | `STATIC` + `SS_ICON` | — | Missing | |
| Picture static | `STATIC` + `SS_BITMAP` / `SS_ENHMETAFILE` | — | Missing | |
| Single-line edit | `EDIT` | `thEditBox` | Wrapped | `Text`, caret, `OnKeyDown` (`thKeyEvent`), read-only, password, max length, selection. No number style or cue banner. |
| Multiline edit | `EDIT` + `ES_MULTILINE` | `thMemo` | Wrapped | `Text`, `ScrollDown`, read-only, max length, selection, `OnKeyDown`. No load/save file helpers. |
| Combo box | `COMBOBOX` | `thComboBox` | Wrapped | Items add/remove/index; `eStyle` list / dropdown / simple at create (default list). No images or autocomplete. |
| Extended combo box | `ComboBoxEx32` | — | Missing | |
| List box | `LISTBOX` | `thListBox` | Wrapped | Items, selection events, `eSelectMode` single / multiple / extended. No owner-draw or horizontal extent. |
| Scroll bar | `SCROLLBAR` | — | Missing | Window scroll styles on some children only. |

## Common controls (`commctrl.h`)

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Toolbar | `ToolbarWindow32` | `thToolbar` / `thToolbarItem` | Wrapped | Text items, `OnClick`, insert/remove, `L"-"` separator, enable/check, image index, `SetImageList`. No embedded controls. |
| List view | `SysListView32` (`WC_LISTVIEW`) | `thListView` | Partial | Columns, items, subitems, `SetView`, `GetText`, `OnItemSelect` / `OnDoubleClick`, `SetImageList`. No checkboxes, sort, edit labels, or virtual mode. |
| Tree view | `SysTreeView32` | `thTreeView` / `thTreeViewNode` | Wrapped | Nodes add/remove, text, `OnSelect`, optional image list. |
| Header | `SysHeader32` | — | Missing | Used internally by list-view. |
| Tab control | `SysTabControl32` | `thTabControl` / `thTabPage` | Wrapped | Pages as child panels; `OnChange`. |
| Status bar | `msctls_statusbar32` | `thStatusBar` | Wrapped | Parts, text, size grip, bottom/right anchors. |
| Progress bar | `msctls_progress32` | `thProgressBar` | Wrapped | Range, position, marquee. |
| Trackbar / slider | `msctls_trackbar32` | `thTrackBar` | Wrapped | Range, position, `OnChange` via `WM_HSCROLL`. |
| Up-down / spin | `msctls_updown32` | — | Missing | |
| Tooltip | `tooltips_class32` | `thTooltip` | Wrapped | `AddTool` / `SetText` / `GetText` / `RemoveTool` for any `thWindow`. |
| Rebar | `ReBarWindow32` | — | Missing | |
| Date-time picker | `SysDateTimePick32` | — | Missing | |
| Month calendar | `SysMonthCal32` | — | Missing | |
| Hot-key | `msctls_hotkey32` | — | Missing | |
| Animate | `SysAnimate32` | — | Missing | |
| IP address | `SysIPAddress32` | — | Missing | |
| SysLink / hyperlink | `SysLink` | — | Missing | |
| Pager | `SysPager` | — | Missing | |
| Native font control | `SysNativeFontCtl` | — | Missing | |
| Image list | `ImageList_*` | `thImageList` | Wrapped | Create/destroy, `AddIcon` / `AddBitmap`. Attach via `thListView::SetImageList` and `thToolbar::SetImageList`. |

## Rich text and grids

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Rich Edit | `RICHEDIT` / `RICHEDIT_CLASS` / `MSFTEDIT_CLASS` | — | Missing | Native Rich Edit is not wrapped. |
| Scintilla editor | `Scintilla` | `thRichEdit` | Wrapped | Wrapper over Scintilla (unchanged). `Text` / `GetText`, `eLexer` (`cpp` / `none`), read-only. Default C++ lexer colors. External `SciLexer.lib`. |
| Data grid | none (custom) | `thStringGrid` | Wrapped | Wrapper over SimpleGrid (unchanged). Default 4×16, edit off. Row/col count (grow), `GetCell` / `SetCell`. |

## Menus, accelerators, icons

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Menu bar | `CreateMenu` / `SetMenu` | `thMenu` | Wrapped | Items add/remove, text, submenu, `OnClick`, enable, check. `thForm::SetMenu`. No insert or bitmaps. |
| Popup / context menu | `CreatePopupMenu` / `TrackPopupMenu` | `thPopupMenu` | Wrapped | Show at point; `thWindow::PopupMenu`. Same item API as menu bar. |
| Menu item | `AppendMenu` / `MENUITEMINFO` | `thMenuItem` | Wrapped | Text, submenu, click, enable, check. Owned by `unique_ptr` in the parent menu. Bitmap code compiled out. |
| Accelerator table | `CreateAcceleratorTable` / `TranslateAccelerator` | `thAcceleratorTable` | Wrapped | C++ `ACCEL` array; `thWin32App::Accelerators`. |
| Icon | `LoadImage` / `HICON` | — | Missing | `thIcon` sketched in comments in `thImageList.h`. |
| Cursor | `HCURSOR` | — | Missing | |
| Caret | `CreateCaret` | — | Missing | Edit caret position only on `thEditBox`. |

## Common dialogs and message boxes

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Common dialog base | `commdlg.h` | `thCommonDialog` | Partial | Abstract `Show(thWindow*)`. |
| Open file | `GetOpenFileName` | `thOpenDialog` | Wrapped | Filters + `FileName`. Classic API, not `IFileOpenDialog`. |
| Save file | `GetSaveFileName` | `thSaveDialog` | Wrapped | Same filter helper as open. |
| Color | `ChooseColor` | `thColorDialog` / `thColor` | Wrapped | `thColor::FromRgb`; result on `Color`. |
| Font | `ChooseFont` | `thFontDialog` | Wrapped | Face, size, color; `ApplyTo` a window. |
| Print | `PrintDlg` / `PrintDlgEx` | — | Missing | |
| Page setup | `PageSetupDlg` | — | Missing | |
| Find / replace | `FindText` / `ReplaceText` | — | Missing | |
| Message box | `MessageBox` / `MessageBoxIndirect` | `thMessageBox` | Wrapped | Static `Show`; `eButtons` / `eResult`. |
| Task dialog | `TaskDialog` / `TaskDialogIndirect` | — | Missing | |
| Property sheet / page | `PropertySheet` | — | Missing | |
| Browse for folder | `SHBrowseForFolder` / `IFileDialog` | — | Missing | |

## Shell and other GUI

| Win32 object | Win32 class / API | Wrapper | Status | Notes |
|--------------|-------------------|---------|--------|-------|
| Notify icon (tray) | `Shell_NotifyIcon` | — | Missing | |
| Clipboard | `OpenClipboard` | — | Missing | |
| Drag and drop | `WM_DROPFILES` / OLE DnD | — | Missing | |
| Visual styles / theme | `uxtheme` / ComCtl v6 manifest | — | Partial | Examples enable ComCtl 6. No theme API wrapper. |
| Font object | `HFONT` / `CreateFontIndirect` | `thFont` | Partial | Name and size on a window. No weight, italic, color. |
| File I/O | `CreateFile` | `thFile` | Partial | Open/read/write/size. Not a GUI object; used with open dialog. |

## Summary counts

| Status | Count (rows above) |
|--------|-------------------|
| Wrapped | 30 |
| Partial | 8 |
| Stub | 0 |
| Missing | 33 |

Wrapped: application loop, form, MDI client, button, check box, group box, label, edit, memo, combo, list box, toolbar, tree, tab, status, progress, trackbar, tooltip, image list, Scintilla (`thRichEdit`), StringGrid, menus, accelerators, open/save/font/color dialogs, message box.

Partial: `thWindow` (HWND still public), MDI child (per-child menu compiled out), radio (no `WS_GROUP` helper), list-view (no checkboxes/sort/edit-labels), `thCommonDialog` base, visual styles, `thFont` (name/size only), `thFile`.

Largest remaining gaps: DateTimePicker, UpDown, SysLink, Rebar, native Rich Edit, print/find dialogs, radio group helper, list-view checkboxes.

## Current wrapper map (implemented classes)

```
thObject
├── thWindow
│   ├── thForm
│   ├── thMDIClient
│   ├── thMDIChild
│   ├── thButton
│   ├── thCheckBox
│   ├── thRadioButton
│   ├── thGroupBox
│   ├── thLabel
│   ├── thEditBox
│   ├── thMemo
│   ├── thComboBox
│   ├── thListBox
│   ├── thListView
│   ├── thToolbar
│   ├── thStatusBar
│   ├── thTooltip
│   ├── thProgressBar
│   ├── thTrackBar
│   ├── thTabControl
│   ├── thTabPage
│   ├── thTreeView
│   ├── thRichEdit          (Scintilla)
│   └── thStringGrid        (SimpleGrid)
├── thMenuCommon
│   ├── thMenu
│   └── thPopupMenu
├── thMenuItem
├── thToolbarItem
└── thImageList

not thObject:
  thWin32App, thAcceleratorTable,
  thCommonDialog / thOpenDialog / thSaveDialog / thFontDialog / thColorDialog,
  thMessageBox, thColor, thFile, thFont, thLogger / thWin32Logger
```

## Overhaul plan

The overhaul preserves the event-driven, C++ Builder-style API (`form->Width`, `button->OnClick`). Correctness first, then tests, then existing controls, then missing ones. New features land with tests in the same change.

### Goals

- Correct window lifetime, size, events, and file/dialog helpers on the current set of classes.
- Automated tests for current behavior before large API changes.
- Complete the partial wrappers so examples do not need raw Win32.
- Add the common controls and dialogs a small desktop app actually needs.
- Hide HWND, `WPARAM`, and `LPARAM` from the public API over time.
- Use RAII (`std::unique_ptr`) instead of raw `new` in menus, toolbars, and examples.
- Keep [`docs/`](docs/README.md) in sync: getting started, architecture, per-object picture, **common** settings (caption, font, main callback).

### Non-goals (this overhaul)

- Full Qt/WPF coverage (owner-draw, OLE, ActiveX, accessibility, DPI-per-monitor v2 as a first slice).
- Rewriting Scintilla or SimpleGrid.
- `.rc` dialog-template loading.

### Phase order

| Phase | Name | Why this order |
|-------|------|----------------|
| 0 | Correctness | Bugs in size, lifetime, events, and file I/O make later work and tests lie. |
| 1 | Tests for current code | Safety net before filling APIs. |
| 2 | Finish existing wrappers | Check/radio state, list-view events, menus, toolbar, combo styles. |
| 3 | High-use missing controls | StatusBar, Tab, TreeView, Progress, Trackbar, Tooltip. |
| 4 | Dialogs | MessageBox, Save, Font, Color. |
| 5 | Application loop | Accelerators, exit code, MDI/app state ownership. |
| 6 | Editors and grid | Rename/split Scintilla vs Rich Edit; StringGrid API or drop. |
| 7 | API modernization | Smart pointers, error policy. Public Win32 types stay. |
| 8 | Documentation | `docs/` object pages, pictures, settings tables; update with every public API change. |

Phases 0–8 complete. User docs live in [`docs/`](docs/README.md). Older PNG diagrams remain in `doc/`.

---

### Phase 0 — bugs and correctness

Findings from `code/src` and `code/inc` (not comments-only). Severity: **blocker** breaks tests or common use; **high** wrong behavior; **medium** leak/limitation; **low** polish.

#### Blockers

| ID | Issue | Where | Fix |
|----|--------|--------|-----|
| B1 | `CreateWindowEx` width/height use `AdjustWindowRectEx` `right`/`bottom` instead of `right-left` / `bottom-top`. Left/top are negative for bordered windows, so created windows are smaller than requested. | `thWindow::create` | Pass `rc.right - rc.left` and `rc.bottom - rc.top`. Pass `bMenu` when a menu is present. |
| B2 | `thItemList::Remove` / `thItemList2::Remove` call `vector::erase(int)`. That is not an iterator; the method is a compile error if instantiated. | `thItemList.h` | `erase(begin() + index)` with bounds check; also remove the matching Win32 item. |
| B3 | Open-file default filter is truncated. `thString` (`std::wstring`) stops at the first `\0`, so `"All Files\0*.*\0"` becomes `"All Files"`. | `thCommonDialog.cpp` `OPEN_DIALOG_DEFAULT_FILTER` | Build the filter as a buffer with explicit double-null, not a C-string literal assigned to `thString`. |
| B4 | `OPENFILENAME.nMaxFile = sizeof(szFileName)` is byte size. For Unicode that claims 520 characters for a 260-TCHAR buffer. | `thOpenDialog::show` | `nMaxFile = MAX_PATH` (character count). |
| B5 | `thFile::Read` casts `size_t&` to `LPDWORD`. On x64 `size_t` is 8 bytes and `DWORD` is 4; `ReadFile` writes past the DWORD. | `thFile.cpp` | Local `DWORD bytesRead`; copy out to `size_t`. |
| B6 | Failed `CreateFile` leaves `m_hHandle == INVALID_HANDLE_VALUE`. `IsOpen()` treats any non-NULL handle as open (`INVALID_HANDLE_VALUE` is non-zero). Destructor then `CloseHandle`s a bad handle. | `thFile` | On failure set handle to `NULL`. `IsOpen` is `handle != NULL && handle != INVALID_HANDLE_VALUE`. |
| B7 | List box is created without `LBS_NOTIFY` (and without `WS_TABSTOP` / vertical scroll). `LBN_*` events never fire. | `thListBox.cpp` | `WS_TABSTOP \| WS_VSCROLL \| LBS_NOTIFY \| LBS_NOINTEGRALHEIGHT`. |

#### High

| ID | Issue | Where | Fix |
|----|--------|--------|-----|
| H1 | `thForm::onGetMinMax` body is `#if 0`. Form `Constraints` do nothing. Child `onGetMinMax` still runs. | `thForm.cpp` | Restore min/max using the same client-vs-window convention as `thWidth`/`thHeight`. |
| H2 | Anchor resize uses `newX` when computing the top-unanchored bottom inset (`parent->Height - (newX + Height)`). Should use `newY`. | `thWindow::onResize` | Use `newY`. Add a resize test with `Anchors.Top = false`. |
| H3 | `onResize` returns immediately when it sees an `thMDIClient`, so later siblings are not anchored. | `thWindow::onResize` | Finish the child loop; do not `return` on MDI. |
| H4 | `WM_KEYDOWN` handling is compiled out in `processMessage`. `thEditBox::OnKeyDown` is dead. | `thWindow.cpp`, `thEditBox.cpp` | Dispatch `WM_KEYDOWN` (and optionally `WM_KEYUP`). |
| H5 | `~thWindow` does not `DestroyWindow`. Deleting a C++ object while the HWND still exists leaves a dangling `GWLP_USERDATA`. | `thWindow` | **Skipped.** HWND lifetime is Win32’s. `Destroy()` or the user/parent closes the window. `WM_NCDESTROY` clears the handle. The destructor stays empty so it cannot re-enter `WndProc`. |
| H6 | `thForm::ClearMenu` dereferences `m_menu` with no null check. | `thForm.cpp` | No-op if `m_menu == nullptr`. |
| H7 | `thWin32App::Run` always returns `0`. `PostQuitMessage(n)` / `OnDestroy` returning 1 do not become the process exit code. README claims return 1. | `thWin32App.cpp`, `thWindow::onDestroy` | Return `message.wParam`. Pass the callback result into `PostQuitMessage`. |
| H8 | `GetMessage` returning `-1` logs and continues forever. | `thWin32App::Run` | Break the loop and return an error code. |
| H9 | List-view `InitCommonControlsEx` uses `ICC_BAR_CLASSES` instead of `ICC_LISTVIEW_CLASSES`. | `thListView.cpp` | Use `ICC_LISTVIEW_CLASSES`. |
| H10 | WNDCLASS `hbrBackground = (HBRUSH)COLOR_WINDOW` is missing `+1`. | `thForm.cpp`, `thMDIChild.cpp` | `(HBRUSH)(COLOR_WINDOW + 1)`. |
| H11 | `thEditBox::getDebugIndex` increments then returns, so the first edit is `thEditBox2`. Other classes return then increment. | `thEditBox.cpp` | Match the other controls. |
| H12 | `thSetGetStyle` treats `GetWindowLongPtr == 0` as failure. Style `0` is valid; `SetWindowLongPtr` returning `0` can mean the previous value was `0`. | `thSetGetStyle.h` | `SetLastError(0)` and check `GetLastError` after a `0` return. |

#### Medium

| ID | Issue | Where | Fix |
|----|--------|--------|-----|
| M1 | `g_forms` and `g_pMDI_client` are process globals. App loop and MDI accel assume one MDI client. Destructor does not clear `g_pMDI_client`. | `thForm.cpp`, `thMDIClient.cpp`, `thWin32App.cpp` | Store the list and MDI client on `thWin32App` (or a hidden `thAppState`). **Done** (static form list on `thWin32App`; per-form MDI client handle). |
| M2 | `thFont::set` `DeleteObject`s a font that may still be selected into the window. | `thFont.cpp` | Send `WM_SETFONT` with a stock font, then delete. One `CreateFontIndirect` after both name and size are set. |
| M3 | `thText::getValue` uses raw `new TCHAR[]`. Combo item text does the same. | `thText.cpp`, `thComboBoxItems.cpp` | `std::vector<TCHAR>` like list-box items already do. **Done**. |
| M4 | Menu and toolbar item lists use raw `new`/`delete`. | `thMenuCommon.cpp`, `thToolbar.cpp` | `std::unique_ptr` like `thItemList`. **Done**. |
| M5 | ID pool silently stops at `0xFFFF` and reuses the last id. | `thObject.cpp` | Log and fail create, or recycle freed ids. |
| M6 | `thApplication` is unused; `thWin32App` does not inherit it. | `thApplication.*` | Merge or delete. |
| M7 | `thTypes.h` typedefs `uint32_t` / `uint64_t` and can clash with `<cstdint>`. | `thTypes.h` | Use `<cstdint>` and drop local typedefs. |
| M8 | MDI child is `CreateWindowEx` + `WS_EX_MDICHILD` instead of `CreateMDIWindow` / `WM_MDICREATE`. | `thMDIChild.cpp` | Switch to `CreateMDIWindow`. |
| M9 | `thWindow::processCommandMessage` re-sends `WM_COMMAND` to `lParam`. Easy to recurse if a handler returns 0. | `thWindow.cpp` | Dispatch by child id (`findChildrenByID`) instead of bouncing the message. |
| M10 | Open dialog logs cancel as a warning via `CommDlgExtendedError` (0 on cancel). | `thOpenDialog` | Distinguish cancel from `CommDlgExtendedError != 0`. |
| M11 | `thFile` constructor comment says Open returns 0 on success; the method returns `bool` with true = success. Exclusive share mode (`0`) blocks other readers. | `thFile.cpp` | Fix comment; `FILE_SHARE_READ` for read-only opens. |
| M12 | `cbWndExtra` comment says 4 bytes; `sizeof(thForm*)` is 8 on x64. Extra bytes are unused (`GWLP_USERDATA` is used instead). | `thForm`, `thMDIChild` | Drop unused `cbWndExtra` or document `GWLP_USERDATA`. |

#### Low / API gaps already in the coverage tables

StringGrid default 4×16 with cell get/set. `thRichEdit` wraps Scintilla with a C++ lexer, `GetText`, and read-only. Phase 2 wrapper gaps (check, edit, combo, list, toolbar, menu, image list) are filled.

### Improvements (design, not bugs)

| ID | Change | Rationale |
|----|--------|-----------|
| I1 | Single `InitCommonControlsEx` in `thWin32App` (or first window) with the ICC bits the library needs. | Avoid per-control init and wrong ICC flags. |
| I2 | `thWindow::Invalidate()` / `Update()`. | TODO in `thWindow.h`; needed once owner-draw or custom paint exists. |
| I3 | Style properties as `thSetGetStyle` (read-only, password, multiline) instead of `#if 0` copies in `thWindowStyles.h`. | Matches `DefaultPushStyle` / `Resizable`. |
| I4 | Events use a typed payload (`thKeyEvent`, `thMouseEvent`) instead of raw `thEventParams_t` (`UINT`/`WPARAM`/`LPARAM`). | README: do not leak Win32 types. **Done** for key/mouse; click stays `thEventParams_t`. |
| I5 | `thCheckBox::Checked`, `thRadioButton::Checked`, radio `WS_GROUP` helper. | Controls are unusable for forms without state. |
| I6 | Combo: `CBS_DROPDOWN` / `CBS_SIMPLE` as a style property; expose edit text. | Dropdown-list-only is too narrow. |
| I7 | List-view: `OnSelect`, `OnDoubleClick`, `GetText`, images via `thImageList`. | Example already has list-view but cannot react. |
| I8 | Menu/toolbar: `Enabled`, `Checked`, `Insert`, `Remove`, separators as first-class. | Item lists are append-only. |
| I9 | Geometry: document client size for `thForm`/`thMDIChild` vs outer size for children; one helper for `AdjustWindowRectEx`. | `thWidth`/`thHeight`/`create` each invent this. |
| I10 | Error policy: return `bool` / out-status on operators that cannot throw; log stays for debug. README rejects exceptions. | Operator `=` currently swallows Win32 failures. **Done** (`Ok()` / `LastError()`). |
| I11 | Public headers: one `thWin32App.h` umbrella; do not require users to include internals. Include `thStringGrid` / `thImageList` only if those deps are on. | Template project already omits Scintilla/grid. |
| I12 | Unicode: compile `/DUNICODE` only; drop ANSI `thString` branch if unused. | Less `#ifdef` in tests. |

---

### Phase 1 — tests for current code

Layer A and Layer B live in `tests/win32_gui_tests` (CHECK macros, `thTestPump::Drain`). GitHub Actions builds the solution and runs both layers.

#### Harness

- Add a Google Test (or Catch2) console target `tests/win32_gui_tests` next to `msvc/Win32_gui.vcxproj` and CMake.
- Link `Win32_gui.lib` (and ComCtl32). Scintilla/SimpleGrid tests stay behind optional CMake options so the template-style build can run the core suite.
- Tests need an STA message queue. Helper: create a hidden `thForm`, `ShowWindow(SW_HIDE)`, pump with `PeekMessage` until idle (`thTestPump::Drain()`).
- Tests omit `thWin32App::Run()` (it blocks until quit). Drive messages from the test harness.
- Mark GUI tests `DISABLED_` or a `Gui` gtest filter if the CI agent has no interactive desktop; still run `thFile` / string / list helpers everywhere.
- One test process. Destroy every HWND in `TearDown` so leaks show up as later failures.

#### Layer A — no HWND (run on any agent)

| Test file | Covers |
|-----------|--------|
| `test_thString.cpp` | `WStringToString` / `StringToWString`, empty, embedded not applicable |
| `test_thObject.cpp` | ID pool starts at `ID_POOL_START`, increments, uniqueness |
| `test_thItemList.cpp` | `Add` / `operator[]` / `GetCount`; `Remove` after B2 |
| `test_thFile.cpp` | temp file open/write/read/size/close; failed open `IsOpen()==false`; x64 read length (B5) |
| `test_thDialogFilter.cpp` | filter buffer contains double-null and `*.*` (B3) |

#### Layer B — hidden windows (desktop / local)

Create `thForm` 400×300 hidden. Assert `GetHandle() != NULL`.

| Test file | Covers |
|-----------|--------|
| `test_thForm.cpp` | create, `Text`, `Width`/`Height` client size vs B1, `Show`/`Hide`, `OnDestroy` quit code (H7), `ClearMenu` without menu (H6), `Constraints` after H1 |
| `test_thButton.cpp` | create, `Text`, `BN_CLICKED` via `SendMessage`/`BM_CLICK`, `DefaultPushStyle` |
| `test_thCheckBox.cpp` | create, click; after phase 2, `Checked` |
| `test_thRadioButton.cpp` | two radios, group behavior after phase 2 |
| `test_thLabel.cpp` | `Text` get/set |
| `test_thEditBox.cpp` | `Text`, `SetCaretPosition`, `OnKeyDown` after H4, `ES_AUTOHSCROLL` once added |
| `test_thMemo.cpp` | multiline text, `ScrollDown` |
| `test_thComboBox.cpp` | `Items.Add`/`Remove`/`GetCount`/`SetItemIndex`/`GetText` |
| `test_thListBox.cpp` | items; `OnSelectionChange` after B7 |
| `test_thListView.cpp` | columns, items, subitem text, `SetView` |
| `test_thMenu.cpp` | add items, submenu, click via `WM_COMMAND` with item id |
| `test_thPopupMenu.cpp` | create; command routing |
| `test_thToolbar.cpp` | add item, click via `WM_COMMAND` |
| `test_thAnchors.cpp` | parent resize; right/bottom grow; top-unanchored uses Y (H2); MDI client plus a button both move (H3) |
| `test_thMDI.cpp` | form + client + child; cascade/tile do not crash |
| `test_lifetime.cpp` | `Destroy()` then `WM_NCDESTROY` clears the handle; destructor does not `DestroyWindow` |

Skip or isolate: `thOpenDialog` (modal UI).

#### How to assert events

```cpp
bool clicked = false;
button->OnClick = [&](thObject*, thEventParams_t) {
    clicked = true;
    return 0;
};
SendMessage(button->GetHandle(), BM_CLICK, 0, 0);
thTestPump::Drain();
EXPECT_TRUE(clicked);
```

#### Definition of done for phase 1

- `tests` project builds Debug/Release x64.
- Layer A is green without a desktop.
- Layer B covers every class in `thWin32App.h` except dialogs and optional externals.
- A short `tests/README.md` with the gtest filter for GUI vs headless.

---

### Phase 2 — finish existing wrappers

Work per control, each with a test from phase 1 extended in the same PR.

1. **CheckBox / RadioButton:** `Checked` get/set (`BM_GETCHECK`/`BM_SETCHECK`). Radio group: first in a group gets `WS_GROUP`, or `thRadioGroup`. **Done** (`GetChecked` / `SetChecked`; radio group helper still open).
2. **Edit / Memo:** read-only, password, max length, selection, `ES_AUTOHSCROLL`. Turn on `OnKeyDown`. **Done**.
3. **ComboBox:** style enum (list / dropdown / simple). Keep current default (list) so examples stay valid. **Done**.
4. **ListBox:** after B7, multi-select optional. **Done**.
5. **ListView:** `OnItemSelect`, `OnDoubleClick`; `GetText` on item/subitem; correct ICC; optional checkboxes/images. **Done** except checkboxes/sort/edit-labels.
6. **ImageList:** `AddIcon`/`AddBitmap`, destroy; attach to list-view and toolbar. **Done**.
7. **Toolbar:** insert/remove, separator, image index; `TB_BUTTONSTRUCTSIZE` once per toolbar, not per item. **Done**.
8. **Menu:** enable, check, remove, bitmap optional. **Done** (bitmap still out).
9. **GroupBox:** only a visual parent; document that children are still parented to the form (Win32 group box is not a real container). **Done**.

---

### Phase 3 — high-use missing controls

Add in this order (each is a `thWindow` subclass, ICC bit, events, test, example row in `basic_components`):

1. `thStatusBar` (`msctls_statusbar32`) — parts, text, size grip; auto-anchor bottom. **Done**.
2. `thTooltip` — `AddTool` for any `thWindow`. **Done**.
3. `thProgressBar` — range, position, marquee. **Done**.
4. `thTrackBar` — range, position, `OnChange`. **Done**.
5. `thTabControl` — pages as child panels (helper `thTabPage` that shows/hides a child `thWindow`). **Done**.
6. `thTreeView` — nodes add/remove, `OnSelect`, optional image list. **Done**.

Later: DateTimePicker, UpDown, SysLink, Rebar.

---

### Phase 4 — dialogs

| Class | API | Notes |
|-------|-----|-------|
| `thMessageBox` | `MessageBoxW` | Static `Show(parent, text, caption, buttons)` returning an enum. **Done**. |
| `thSaveDialog` | `GetSaveFileName` | Same filter helper as open (fixed B3/B4). **Done**. |
| `thFontDialog` | `ChooseFont` | Apply to `thFont` / a window. **Done**. |
| `thColorDialog` | `ChooseColor` | Return `COLORREF` wrapped as `thColor`. **Done**. |

Keep classic commdlg first. Vista `IFileDialog` can wait. Tests: filter-string unit tests; MessageBox with `MB_OK` can be skipped in CI or run with a custom hook later.

---

### Phase 5 — application loop

- Move `g_forms` / `g_pMDI_client` into `thWin32App`. **Done** (static `s_forms`; per-form `m_hMDIClient`).
- `Run()` returns quit `wParam`; `GetMessage == -1` exits. **Done**.
- `TranslateAccelerator` with `thAcceleratorTable` (load from a small C++ table, not `.rc` required). **Done**.
- Optional `OnIdle`. **Done**.
- One MDI client per frame, or document the Win32 limit and assert in the `thMDIClient` ctor. **Done**.

---

### Phase 6 — editors and grid

- Rename `thRichEdit` → `thScintilla` **or** add a real `thRichEdit` on `MSFTEDIT_CLASS` and keep Scintilla under the new name. Prefer rename + thin public API (`Text`, lexer enum, read-only). **Done** (kept `thRichEdit` name; Scintilla unchanged; thin API: `Text` / `GetText`, lexer, read-only).
- `thStringGrid`: expose row/col count and cell get/set via SimpleGrid macros, **or** remove from the core lib and leave it in `external/`. The stub is not expanded. **Done** (kept `thStringGrid` name; SimpleGrid unchanged; thin API: row/col count, `GetCell` / `SetCell`).

---

### Phase 7 — API modernization

Do this after tests exist:

- Replace remaining raw owning pointers with `unique_ptr`. **Done** (menu/toolbar items, text/combo buffers).
- Stop returning Win32 types from new public methods; `GetHandle()` stays for escape hatches. **Skipped** (public Win32 types stay, including `GetHandle()`).
- Typed events (I4). **Done** (`thKeyEvent`, `thMouseEvent`; `OnClick` still uses `thEventParams_t`).
- One error convention (I10). **Done** (`thParam::Ok()` / `LastError()` after assignment).
- Optional: move construction to factories so `create()` cannot be forgotten. **Skipped**.

---

### Tests for new features (ongoing)

Rule: no new public method without a test in the same change.

| Feature | Test |
|---------|------|
| New control | Hidden create; set/get the primary property; one event via `SendMessage` + pump |
| New dialog helper | Unit-test argument packing (filters, flags); skip modal UI in CI |
| Accelerators | Register Ctrl+O, post `WM_KEYDOWN`, expect menu/command callback |
| Anchors / layout | Resize parent to a known size, `GetWindowRect` of child |
| Lifetime | Destroy parent, `IsWindow(child)` is false |
| File / string / list | Headless Layer A |

CI job: build x64 Debug, run `--gtest_filter=-*Gui*` on agents without a desktop; run the full filter on a Windows desktop job or local `F5` of the test project.

Manual check still required for: MDI cascade look, open/save dialogs, visual styles, calculator example. Those examples remain; they are not a substitute for Layer B.

A change that adds a **common** public setting (caption, font, primary click/edit callback, items) updates that object page. Object pages omit rare Win32 styles and BN_* events.

---

### Phase 8 — documentation (`docs/`)

**Done.** User docs are in [`docs/`](docs/README.md), separate from the original architecture PNGs in `doc/`. Inventory tables and the architecture class tree match Phases 3–7. Each implemented wrapper has `docs/objects/thX.md` (picture, short sample, common API table).

| Path | Purpose |
|------|---------|
| `docs/README.md` | Index |
| `docs/getting-started.md` | Build, minimal sample, events |
| `docs/architecture.md` | Class tree, message flow, `doc/arch_*.png` |
| `docs/common-settings.md` | Caption, size, font, show, anchors |
| `docs/objects/*.md` | Picture + **common** settings only |
| `docs/images/*.svg` | Schematic Win32-classic pictures (`generate_object_pictures.py`) |

Document only what people set day to day: caption (`Text`), font, size, the main callback (`OnClick`, `OnSelectChange`, `OnKeyDown`), and item lists. Skip rare styles and extra BN_*/LBN_* events.

Rules for later work:

1. New wrapper class → new `docs/objects/thX.md` with picture, short sample, and the common settings table.
2. New *common* API (click, text, items) → one row on that page. Leave inherited fields on `common-settings.md`.
3. Pictures stay in the SVG generator; live screenshots stay in `doc/` (`basic_example.png`).
4. Root `README.md` points here; do not duplicate the object catalog there.

)
