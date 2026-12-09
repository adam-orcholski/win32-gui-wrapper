# Architecture

All visual HWND wrappers derive from `thWindow`, which derives from `thObject` (numeric id + debug name).

## Class tree (windows)

![Window hierarchy](../doc/arch_1.png)

![More window subclasses](../doc/arch_2.png)

```mermaid
classDiagram
    thObject <|-- thWindow
    thWindow <|-- thForm
    thWindow <|-- thMDIClient
    thWindow <|-- thMDIChild
    thWindow <|-- thButton
    thWindow <|-- thCheckBox
    thWindow <|-- thRadioButton
    thWindow <|-- thGroupBox
    thWindow <|-- thLabel
    thWindow <|-- thEditBox
    thWindow <|-- thMemo
    thWindow <|-- thComboBox
    thWindow <|-- thListBox
    thWindow <|-- thListView
    thWindow <|-- thToolbar
    thWindow <|-- thStatusBar
    thWindow <|-- thTooltip
    thWindow <|-- thProgressBar
    thWindow <|-- thTrackBar
    thWindow <|-- thTabControl
    thWindow <|-- thTabPage
    thWindow <|-- thTreeView
    thWindow <|-- thRichEdit
    thWindow <|-- thStringGrid
```

## Non-window objects

![Menus and toolbar items](../doc/arch_3.png)

```mermaid
classDiagram
    thObject <|-- thMenuCommon
    thMenuCommon <|-- thMenu
    thMenuCommon <|-- thPopupMenu
    thObject <|-- thMenuItem
    thObject <|-- thToolbarItem
    thObject <|-- thImageList
    class thWin32App
    class thAcceleratorTable
    thWin32App --> thAcceleratorTable : Accelerators
    thCommonDialog <|-- thOpenDialog
    thCommonDialog <|-- thSaveDialog
    thCommonDialog <|-- thFontDialog
    thCommonDialog <|-- thColorDialog
    class thMessageBox
    class thColor
    class thFont
    class thFile
```

![Dialogs and file](../doc/arch_6.png)

`thOpenDialog`, `thSaveDialog`, `thFontDialog`, and `thColorDialog` extend `thCommonDialog`. `thMessageBox` is a static helper. `thFile`, `thFont`, `thColor`, `thWin32App`, and `thAcceleratorTable` are not `thObject`s.

## Parameters

Geometry and caption are `thParam<T>` members with assignment operators (`form->Width = 800`). `Width.Ok()` is true when the last set succeeded; `LastError()` is the Win32 error when it failed.

![thParam](../doc/arch_4.png)

List-view columns/items use `thItemList`.

![List-view items](../doc/arch_5.png)

## Message flow

1. `thWin32App::Run` calls `GetMessage`, or `PeekMessage` when `OnIdle` is set.
2. If `Accelerators` has a table, `TranslateAccelerator` on the active root window.
3. `TranslateMDISysAccel` on each form that has an MDI client (`thForm::GetMDIClientHandle`).
4. `IsDialogMessage` on each registered `thForm` (Tab order). Forms register with a static list on `thWin32App`.
5. Else `TranslateMessage` / `DispatchMessage`.
6. Top-level windows use `WinProc`; children use `ChildWindProc` (`SetWindowSubclass`).
7. `thWindow::processMessage` handles size, close, command, notify, context menu.
8. `WM_COMMAND` / `WM_NOTIFY` dispatch by child HWND to the matching wrapper (no `SendMessage` bounce). The child fills `OnClick` and similar.

`GetMessage == 0` returns `wParam`. `GetMessage == -1` returns `-1`. `OnIdle` returning `0` calls `WaitMessage`.

Create path: derived ctor fills `m_sWindowArgs` → `create()` → `CreateWindowEx` → default font.

PlantUML sources for the PNG diagrams: `doc/arch_*.txt`.
