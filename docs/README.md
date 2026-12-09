# win32-gui-wrapper documentation

C++ event-driven wrapper around native Win32 windows and common controls. Public entry point: `#include "thWin32App.h"`.

This tree is the user-facing documentation (overhaul Phase 8). Older architecture diagrams live in [`../doc/`](../doc/). Coverage vs raw Win32 is in [`../ai_overhaul_plan.md`](../ai_overhaul_plan.md). Each implemented wrapper has a page under [objects/](objects/README.md): schematic picture, short sample, common settings only.

## Contents

| Page | What it covers |
|------|----------------|
| [Getting started](getting-started.md) | Build, minimal window, events, examples |
| [Architecture](architecture.md) | Class tree, message flow, pictures |
| [Common settings](common-settings.md) | Caption, size, font, show |
| [Objects](objects/README.md) | Picture and common settings per class |

## Object catalog

Each object page has a schematic picture, a short sample, and typical settings (caption, font, main callback). Pictures are Win32-classic SVGs in `docs/images/` (regenerate with `python docs/images/generate_object_pictures.py`).

| Object | Role |
|--------|------|
| [thWin32App](objects/thWin32App.md) | Message loop |
| [thAcceleratorTable](objects/thAcceleratorTable.md) | Keyboard accelerators |
| [thWindow](objects/thWindow.md) | Base HWND wrapper |
| [thForm](objects/thForm.md) | Top-level window |
| [thButton](objects/thButton.md) | Push button |
| [thCheckBox](objects/thCheckBox.md) | Check box |
| [thRadioButton](objects/thRadioButton.md) | Radio button |
| [thGroupBox](objects/thGroupBox.md) | Group frame |
| [thLabel](objects/thLabel.md) | Static text |
| [thEditBox](objects/thEditBox.md) | Single-line edit |
| [thMemo](objects/thMemo.md) | Multiline edit |
| [thComboBox](objects/thComboBox.md) | Combo box |
| [thListBox](objects/thListBox.md) | List box |
| [thListView](objects/thListView.md) | Report list view |
| [thToolbar](objects/thToolbar.md) | Toolbar |
| [thStatusBar](objects/thStatusBar.md) | Status bar |
| [thTooltip](objects/thTooltip.md) | Tooltip |
| [thProgressBar](objects/thProgressBar.md) | Progress bar |
| [thTrackBar](objects/thTrackBar.md) | Trackbar |
| [thTabControl](objects/thTabControl.md) | Tab control |
| [thTreeView](objects/thTreeView.md) | Tree view |
| [thMenu](objects/thMenu.md) | Menu bar |
| [thPopupMenu](objects/thPopupMenu.md) | Context menu |
| [thMDIClient](objects/thMDIClient.md) | MDI client |
| [thMDIChild](objects/thMDIChild.md) | MDI child |
| [thRichEdit](objects/thRichEdit.md) | Scintilla editor |
| [thStringGrid](objects/thStringGrid.md) | SimpleGrid wrapper |
| [thOpenDialog](objects/thOpenDialog.md) | Open-file dialog |
| [thSaveDialog](objects/thSaveDialog.md) | Save-file dialog |
| [thFontDialog](objects/thFontDialog.md) | Font dialog |
| [thColorDialog](objects/thColorDialog.md) | Color dialog |
| [thMessageBox](objects/thMessageBox.md) | Message box |
| [thColor](objects/thColor.md) | RGB color |
| [thFont](objects/thFont.md) | Window font |
| [thImageList](objects/thImageList.md) | Image list |
| [thFile](objects/thFile.md) | File I/O helper |
