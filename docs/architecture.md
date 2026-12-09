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
```

![Dialogs and file](../doc/arch_6.png)

`thOpenDialog` extends `thCommonDialog`. `thFile`, `thFont`, `thWin32App` are not `thObject`s.

## Parameters

Geometry and caption are `thParam<T>` members with assignment operators (`form->Width = 800`).

![thParam](../doc/arch_4.png)

List-view columns/items use `thItemList`.

![List-view items](../doc/arch_5.png)

## Message flow

1. `thWin32App::Run` calls `GetMessage`.
2. If an MDI client exists, `TranslateMDISysAccel`.
3. Else `IsDialogMessage` on each `thForm` in `g_forms` (Tab order).
4. Else `TranslateMessage` / `DispatchMessage`.
5. Top-level windows use `WinProc`; children use `ChildWindProc` (`SetWindowSubclass`).
6. `thWindow::processMessage` handles size, close, command, notify, context menu.
7. `WM_COMMAND` / `WM_NOTIFY` are forwarded to the child, which fills `OnClick` and similar.

Create path: derived ctor fills `m_sWindowArgs` → `create()` → `CreateWindowEx` → default font.

PlantUML sources for the PNG diagrams: `doc/arch_*.txt`.
