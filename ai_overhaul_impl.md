# Implementation notes

Working log for `feature/ai_overhaul`. Plan: [`ai_overhaul_plan.md`](ai_overhaul_plan.md). Docs: [`docs/`](docs/README.md).

## Current slice

**Phase 3.** `thStatusBar` and `thTooltip` are complete. Remaining in this phase: Progress, Trackbar, Tab, TreeView, each with tests.

## Decisions

| Topic | Choice |
|-------|--------|
| `AdjustWindowRectEx` | Skip when width or height is `CW_USEDEFAULT` (toolbar). `bMenu` is true only for non-child windows that already have an `HMENU` (forms set menu after create, so first create stays `FALSE`). |
| `thItemList::Remove` | Bounds-checked `erase(begin() + i)`. List-view and column native rows are not deleted by this call; that belongs to a later list-view API pass. |
| Open-dialog filter | `std::vector<TCHAR>` with an explicit trailing extra `\0`. Default `All Files` / `*.*` is a `TCHAR` blob, never a `thString`. |
| `OnDestroy` / `Run` | Non-zero `OnDestroy` is both “quit” and the process exit code (`PostQuitMessage(result)`). `Run` returns `msg.wParam`. `GetMessage == -1` returns `-1`. |
| `WM_KEYDOWN` | Dispatched. No callback → return 0 so `DefSubclassProc` still types into the edit. |
| `~thWindow` | `DestroyWindow` if `IsWindow`. `WM_NCDESTROY` nulls `m_hWinHandle` so the dtor does not double-destroy. |
| Form `Constraints` | Values are **client** sizes; convert with `AdjustWindowRectEx` into `MINMAXINFO` track sizes. |

## ID checklist

| ID | Status |
|----|--------|
| B1 create size | done |
| B2 item-list erase | done |
| B3 default open filter | done |
| B4 `nMaxFile` chars | done |
| B5 `Read` DWORD | done |
| B6 failed-open handle | done |
| B7 list box `LBS_NOTIFY` | done |
| H1 form constraints | done |
| H2 anchor `newY` | done |
| H3 MDI resize siblings | done |
| H4 `WM_KEYDOWN` | done |
| H5 HWND lifetime | done |
| H6 `ClearMenu` null | done |
| H7 `Run` exit code | done |
| H8 `GetMessage` -1 | done |
| H9 list-view ICC | done |
| H10 `COLOR_WINDOW+1` | done |
| H11 edit debug index | done |
| H12 style Get/Set last error | done |
| M9 command/notify bounce | done (dispatch by child HWND, no `SendMessage` back) |
| M1–M8, M10–M12 | not started |
| Phase 1 tests Layer A | done (CHECK harness, no gtest fetch) |
| Phase 1 tests Layer B | done (hidden form + `thTestPump::Drain`) |
| I5 check/radio Checked | done (`GetChecked` / `SetChecked`) |
| Phase 2 edit/memo | done (read-only, password, max length, selection, `ES_AUTOHSCROLL`, memo `OnKeyDown`) |
| Phase 2 combo style | done (`eStyle` list/dropdown/simple at create; default list) |
| Phase 2 list-box multi | done (`eSelectMode`, `GetSelected`/`SetSelected`) |
| Phase 2 list-view GetText/events | done |
| Phase 2 ImageList | done (`AddIcon` / `AddBitmap`, attach to list-view and toolbar) |
| Phase 2 toolbar | done (insert/remove, `L"-"` separator, image index, enable/check, `TB_BUTTONSTRUCTSIZE` once) |
| Phase 2 menu | done (enable, check, remove) |
| Phase 2 group box | done (docs + test: children parented to the form) |
| Phase 3 StatusBar | done (parts, text, size grip, bottom/right anchors) |
| Phase 3 Tooltip | done (`AddTool` / `SetText` / `GetText` / `RemoveTool`) |

## Build

Visual Studio 18 Community defaults to toolset `v145`. Projects were pinned to `v143` (MSB8020). All `.vcxproj` files use `$(DefaultPlatformToolset)` so VS 2022 and VS 18 each pick their default. Debug|x64 solution build succeeded.

## Tests and CI

`tests/win32_gui_tests` is a console exe (small CHECK macros, no Google Test download). Layer A covers `thString`, `thObject` IDs, `thItemList`/`thItemList2` Remove, `thFile` I/O, and `thOpenDialog::Filter`. Layer B creates a hidden `thForm` and pumps with `PeekMessage` (`thTestPump::Drain`). The test exe embeds the Common Controls 6 manifest. `getFilterString` stays private; the default `*.*` packing is still untested until a public getter or friend is added.

`WM_COMMAND` / `WM_NOTIFY` no longer `SendMessage` back to the child (M9). That bounce crashed list-view creation during `WM_SETFONT` (`NM_CUSTOMDRAW`). Dispatch is by child HWND; menu commands (`lParam == 0`) still fall through to `processMenuCommandMessage`.

GitHub Actions `.github/workflows/ci.yml`: job `build` (Debug and Release x64 of the full solution) and job `test` (Debug x64 build + `x64\Debug\win32_gui_tests.exe`).

## Child control background

`WM_CTLCOLORSTATIC` returns `GetSysColorBrush(COLOR_WINDOW)` so radio, checkbox, label, and group-box captions match the form after H10.

## Follow-ups

- Phase 3: Progress, Trackbar, Tab, TreeView.
- List-view `Remove` should `ListView_DeleteItem` / `DeleteColumn`.
- `g_forms` / `g_pMDI_client` into `thWin32App` (M1, phase 5).
