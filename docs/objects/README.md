# Objects

Picture, a short sample, and typical settings (caption, font, primary callback, items). Shared window fields: [common settings](../common-settings.md).

| Class | Common use |
|-------|------------|
| [thWin32App](thWin32App.md) | `Run()`, `OnIdle`, accelerators |
| [thAcceleratorTable](thAcceleratorTable.md) | `ACCEL` table for `TranslateAccelerator` |
| [thWindow](thWindow.md) | caption, size, font |
| [thForm](thForm.md) | caption, size, menu, `OnClose` / `OnDestroy` |
| [thButton](thButton.md) | caption, `OnClick` |
| [thCheckBox](thCheckBox.md) | caption, `OnClick` |
| [thRadioButton](thRadioButton.md) | caption, `OnClick` |
| [thGroupBox](thGroupBox.md) | caption (visual frame; children parented to the form) |
| [thLabel](thLabel.md) | caption |
| [thEditBox](thEditBox.md) | `Text`, `OnKeyDown` |
| [thMemo](thMemo.md) | `Text` |
| [thComboBox](thComboBox.md) | `Items`, `OnSelectChange` |
| [thListBox](thListBox.md) | `Items`, `OnSelectionChange` |
| [thListView](thListView.md) | columns, items |
| [thToolbar](thToolbar.md) | item text, `OnClick`, insert/remove |
| [thStatusBar](thStatusBar.md) | parts, text, size grip |
| [thTooltip](thTooltip.md) | `AddTool` hover text |
| [thProgressBar](thProgressBar.md) | range, position, marquee |
| [thTrackBar](thTrackBar.md) | range, position, `OnChange` |
| [thTabControl](thTabControl.md) | pages, `OnChange` |
| [thTreeView](thTreeView.md) | nodes, `OnSelect` |
| [thMenu](thMenu.md) | item text, `OnClick`, enable/check |
| [thPopupMenu](thPopupMenu.md) | item text, `OnClick` |
| [thMDIClient](thMDIClient.md) | cascade / tile |
| [thMDIChild](thMDIChild.md) | caption, `OnClose` |
| [thRichEdit](thRichEdit.md) | `Text`, lexer, read-only (Scintilla) |
| [thStringGrid](thStringGrid.md) | rows, columns, `GetCell` / `SetCell` (SimpleGrid) |
| [thOpenDialog](thOpenDialog.md) | `Show`, `FileName` |
| [thSaveDialog](thSaveDialog.md) | `Show`, `FileName` |
| [thFontDialog](thFontDialog.md) | `Show`, `ApplyTo` |
| [thColorDialog](thColorDialog.md) | `Show`, `Color` |
| [thMessageBox](thMessageBox.md) | `Show` |
| [thColor](thColor.md) | `FromRgb` |
| [thFont](thFont.md) | name, size |
| [thImageList](thImageList.md) | `AddIcon` / `AddBitmap`, attach to list-view and toolbar |
| [thFile](thFile.md) | open / read / write |
