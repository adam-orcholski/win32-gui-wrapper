"""Generate simple Win32-classic SVG pictures for docs/objects pages."""
from pathlib import Path

OUT = Path(__file__).resolve().parent

FACE = "#ece9d8"
FACE2 = "#d4d0c8"
WHITE = "#ffffff"
BLACK = "#000000"
NAVY = "#0a246a"
GRAY = "#808080"
DK = "#404040"
BLUE_SEL = "#0a246a"
TEXT = "#000000"
EDIT_BG = "#ffffff"
TITLE = "#0a246a"
TITLE_INACT = "#808080"


def svg(w, h, body, title=""):
    return f'''<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" role="img" aria-label="{title}">
  <rect width="{w}" height="{h}" fill="#f7f7f7"/>
  {body}
</svg>
'''


def bevel_out(x, y, w, h, fill=FACE):
    # raised 3D
    return f'''
  <rect x="{x}" y="{y}" width="{w}" height="{h}" fill="{fill}"/>
  <path d="M{x} {y + h} L{x} {y} L{x + w} {y}" fill="none" stroke="{WHITE}" stroke-width="1"/>
  <path d="M{x} {y + h} L{x + w} {y + h} L{x + w} {y}" fill="none" stroke="{DK}" stroke-width="1"/>
  <path d="M{x + 1} {y + h - 1} L{x + w - 1} {y + h - 1} L{x + w - 1} {y + 1}" fill="none" stroke="{GRAY}" stroke-width="1"/>
'''


def bevel_in(x, y, w, h, fill=WHITE):
    return f'''
  <rect x="{x}" y="{y}" width="{w}" height="{h}" fill="{fill}"/>
  <path d="M{x} {y + h} L{x} {y} L{x + w} {y}" fill="none" stroke="{GRAY}" stroke-width="1"/>
  <path d="M{x + 1} {y + h - 1} L{x + 1} {y + 1} L{x + w - 1} {y + 1}" fill="none" stroke="{DK}" stroke-width="1"/>
  <path d="M{x} {y + h} L{x + w} {y + h} L{x + w} {y}" fill="none" stroke="{WHITE}" stroke-width="1"/>
'''


def caption_bar(x, y, w, title, active=True):
    bg = TITLE if active else TITLE_INACT
    return f'''
  <rect x="{x}" y="{y}" width="{w}" height="18" fill="{bg}"/>
  <text x="{x + 6}" y="{y + 13}" font-family="Tahoma, Segoe UI, sans-serif" font-size="11" fill="{WHITE}">{title}</text>
  <rect x="{x + w - 16}" y="{y + 3}" width="12" height="12" fill="{FACE2}" stroke="{BLACK}" stroke-width="0.5"/>
  <text x="{x + w - 13}" y="{y + 12}" font-family="Tahoma, sans-serif" font-size="9" fill="{BLACK}">x</text>
'''


def window_frame(x, y, w, h, title):
    return (
        bevel_out(x, y, w, h, FACE)
        + caption_bar(x + 3, y + 3, w - 6, title)
        + f'<rect x="{x + 3}" y="{y + 22}" width="{w - 6}" height="{h - 26}" fill="{FACE}"/>'
    )


def text(x, y, s, size=11, fill=TEXT, anchor="start", weight="normal"):
    return (
        f'<text x="{x}" y="{y}" font-family="Tahoma, Segoe UI, sans-serif" '
        f'font-size="{size}" font-weight="{weight}" fill="{fill}" text-anchor="{anchor}">{s}</text>'
    )


pictures = {}

# thForm
pictures["thForm"] = svg(420, 260, window_frame(20, 16, 380, 228, "thForm") + text(36, 52, "Client area") +
    bevel_out(36, 200, 80, 24) + text(76, 216, "OK", anchor="middle"), "thForm top-level window")

# thButton
pictures["thButton"] = svg(280, 90, bevel_out(40, 28, 200, 32) + text(140, 49, "Caption", anchor="middle"), "thButton")

# thCheckBox
pictures["thCheckBox"] = svg(280, 90,
    bevel_in(40, 36, 16, 16, WHITE)
    + f'<path d="M43 44 L47 48 L54 39" fill="none" stroke="{BLACK}" stroke-width="2"/>'
    + text(64, 49, "Caption"), "thCheckBox")

# thRadioButton
pictures["thRadioButton"] = svg(280, 110,
    f'<circle cx="48" cy="36" r="8" fill="{WHITE}" stroke="{GRAY}" stroke-width="1"/>'
    f'<circle cx="48" cy="36" r="4" fill="{BLACK}"/>'
    + text(64, 40, "Option A")
    + f'<circle cx="48" cy="68" r="8" fill="{WHITE}" stroke="{GRAY}" stroke-width="1"/>'
    + text(64, 72, "Option B"), "thRadioButton")

# thGroupBox
pictures["thGroupBox"] = svg(320, 140,
    f'<rect x="24" y="28" width="272" height="96" fill="none" stroke="{GRAY}"/>'
    f'<rect x="40" y="20" width="70" height="16" fill="{FACE}"/>'
    + text(44, 32, "Caption")
    + text(44, 64, "Child controls go here"), "thGroupBox")

# thLabel
pictures["thLabel"] = svg(280, 70, text(40, 40, "Static caption text"), "thLabel")

# thEditBox
pictures["thEditBox"] = svg(320, 80, bevel_in(24, 28, 272, 24, EDIT_BG) + text(32, 45, "editable text") +
    f'<rect x="118" y="32" width="1" height="16" fill="{BLACK}"/>', "thEditBox")

# thMemo
pictures["thMemo"] = svg(320, 160, bevel_in(24, 16, 272, 128, EDIT_BG)
    + text(32, 36, "Line 1")
    + text(32, 52, "Line 2")
    + text(32, 68, "Line 3")
    + f'<rect x="280" y="18" width="14" height="124" fill="{FACE2}"/>'
    + bevel_out(280, 18, 14, 20, FACE), "thMemo")

# thComboBox
pictures["thComboBox"] = svg(320, 140,
    bevel_in(24, 20, 272, 24, EDIT_BG)
    + text(32, 37, "Selected item")
    + bevel_out(272, 22, 22, 20, FACE)
    + f'<path d="M279 30 L283 38 L287 30" fill="{BLACK}"/>'
    + bevel_in(24, 44, 272, 80, WHITE)
    + f'<rect x="26" y="46" width="268" height="16" fill="{BLUE_SEL}"/>'
    + text(32, 58, "Selected item", fill=WHITE)
    + text(32, 74, "Item 2")
    + text(32, 90, "Item 3"), "thComboBox")

# thListBox
pictures["thListBox"] = svg(300, 160, bevel_in(24, 16, 252, 128, WHITE)
    + f'<rect x="26" y="18" width="232" height="16" fill="{BLUE_SEL}"/>'
    + text(32, 30, "Item 0", fill=WHITE)
    + text(32, 46, "Item 1")
    + text(32, 62, "Item 2")
    + text(32, 78, "Item 3")
    + f'<rect x="258" y="18" width="16" height="124" fill="{FACE2}"/>', "thListBox")

# thListView
pictures["thListView"] = svg(380, 180, bevel_in(16, 12, 348, 156, WHITE)
    + f'<rect x="18" y="14" width="328" height="20" fill="{FACE2}"/>'
    + text(24, 28, "Name")
    + text(160, 28, "Size")
    + text(260, 28, "Type")
    + f'<line x1="18" y1="34" x2="346" y2="34" stroke="{GRAY}"/>'
    + f'<rect x="18" y="36" width="328" height="16" fill="{BLUE_SEL}"/>'
    + text(24, 48, "readme.txt", fill=WHITE)
    + text(160, 48, "2 KB", fill=WHITE)
    + text(260, 48, "Text", fill=WHITE)
    + text(24, 64, "app.exe")
    + text(160, 64, "128 KB")
    + text(260, 64, "Application"), "thListView")

# thTooltip
pictures["thTooltip"] = svg(320, 90,
    bevel_out(80, 36, 80, 28)
    + text(120, 54, "Save", anchor="middle")
    + bevel_out(150, 12, 140, 22, "#ffffe1")
    + f'<rect x="150" y="12" width="140" height="22" fill="none" stroke="{BLACK}" stroke-width="1"/>'
    + text(220, 27, "Saves the file", anchor="middle", size=10), "thTooltip")

# thTrackBar
pictures["thTrackBar"] = svg(360, 70,
    f'<line x1="32" y1="32" x2="328" y2="32" stroke="{GRAY}" stroke-width="3"/>'
    + bevel_out(148, 18, 16, 28, FACE)
    + "".join(
        f'<line x1="{32 + i * 37}" y1="48" x2="{32 + i * 37}" y2="54" stroke="{DK}"/>'
        for i in range(9)
    ), "thTrackBar")

# thTabControl
pictures["thTabControl"] = svg(360, 160,
    bevel_out(20, 16, 320, 128, FACE)
    + f'<rect x="24" y="20" width="70" height="22" fill="{WHITE}" stroke="{GRAY}"/>'
    + text(59, 35, "Info", anchor="middle")
    + f'<rect x="94" y="20" width="70" height="22" fill="{FACE2}" stroke="{GRAY}"/>'
    + text(129, 35, "Tree", anchor="middle")
    + bevel_in(28, 42, 304, 94, WHITE)
    + text(40, 70, "Tab page"), "thTabControl")

# thTreeView
pictures["thTreeView"] = svg(300, 160,
    bevel_in(20, 16, 260, 128, WHITE)
    + text(48, 40, "Root")
    + f'<line x1="32" y1="44" x2="32" y2="72" stroke="{GRAY}"/>'
    + f'<line x1="32" y1="72" x2="48" y2="72" stroke="{GRAY}"/>'
    + text(56, 76, "Child")
    + f'<line x1="32" y1="72" x2="32" y2="96" stroke="{GRAY}"/>'
    + f'<line x1="32" y1="96" x2="48" y2="96" stroke="{GRAY}"/>'
    + text(56, 100, "Leaf"), "thTreeView")

# thMessageBox
pictures["thMessageBox"] = svg(360, 160,
    window_frame(40, 20, 280, 120, "Message")
    + text(80, 70, "File saved.")
    + bevel_out(150, 96, 64, 24)
    + text(182, 112, "OK", anchor="middle"), "thMessageBox")

# thSaveDialog
pictures["thSaveDialog"] = svg(400, 240,
    window_frame(20, 12, 360, 216, "Save As")
    + text(36, 52, "Save in:")
    + bevel_in(100, 40, 200, 20, WHITE)
    + text(108, 54, "Documents")
    + bevel_in(36, 68, 328, 90, WHITE)
    + text(44, 86, "notes.txt")
    + text(36, 176, "File name:")
    + bevel_in(110, 164, 180, 20, WHITE)
    + text(118, 178, "notes.txt")
    + bevel_out(300, 162, 64, 24)
    + text(332, 178, "Save", anchor="middle"), "thSaveDialog")

# thFontDialog
pictures["thFontDialog"] = svg(360, 180,
    window_frame(20, 12, 320, 156, "Font")
    + text(36, 52, "Font:")
    + bevel_in(80, 40, 140, 20, WHITE)
    + text(88, 54, "Arial")
    + text(36, 80, "Size:")
    + bevel_in(80, 68, 60, 20, WHITE)
    + text(88, 82, "12")
    + bevel_out(220, 124, 64, 24)
    + text(252, 140, "OK", anchor="middle"), "thFontDialog")

# thColorDialog
pictures["thColorDialog"] = svg(360, 180,
    window_frame(20, 12, 320, 156, "Color")
    + f'<rect x="36" y="48" width="28" height="20" fill="#ff0000" stroke="{BLACK}"/>'
    + f'<rect x="68" y="48" width="28" height="20" fill="#00ff00" stroke="{BLACK}"/>'
    + f'<rect x="100" y="48" width="28" height="20" fill="#0000ff" stroke="{BLACK}"/>'
    + f'<rect x="36" y="80" width="92" height="40" fill="#204a87" stroke="{BLACK}"/>'
    + bevel_out(220, 124, 64, 24)
    + text(252, 140, "OK", anchor="middle"), "thColorDialog")

# thColor
pictures["thColor"] = svg(240, 90,
    f'<rect x="32" y="28" width="48" height="40" fill="#cc0000" stroke="{BLACK}"/>'
    + text(96, 52, "RGB 204, 0, 0"), "thColor")

# thProgressBar
pictures["thProgressBar"] = svg(360, 70,
    bevel_in(24, 24, 312, 22, WHITE)
    + f'<rect x="26" y="26" width="124" height="18" fill="{NAVY}"/>', "thProgressBar")

# thStatusBar
pictures["thStatusBar"] = svg(420, 70,
    bevel_in(12, 24, 396, 22, FACE)
    + f'<line x1="140" y1="26" x2="140" y2="44" stroke="{GRAY}"/>'
    + f'<line x1="280" y1="26" x2="280" y2="44" stroke="{GRAY}"/>'
    + text(20, 40, "Ready")
    + text(152, 40, "INS")
    + text(292, 40, "Ln 1")
    + bevel_out(388, 28, 16, 14, FACE2), "thStatusBar")

# thToolbar
pictures["thToolbar"] = svg(400, 80,
    bevel_out(12, 20, 376, 40, FACE)
    + bevel_out(20, 26, 56, 28)
    + text(48, 44, "New", anchor="middle")
    + bevel_out(80, 26, 56, 28)
    + text(108, 44, "Open", anchor="middle")
    + bevel_out(140, 26, 56, 28)
    + text(168, 44, "Save", anchor="middle"), "thToolbar")

# thMenu
pictures["thMenu"] = svg(400, 140,
    window_frame(16, 12, 368, 116, "thForm")
    + f'<rect x="19" y="34" width="362" height="20" fill="{FACE}"/>'
    + text(28, 48, "File")
    + text(64, 48, "Edit")
    + text(104, 48, "Windows")
    + bevel_out(24, 54, 120, 64, WHITE)
    + f'<rect x="26" y="56" width="116" height="16" fill="{BLUE_SEL}"/>'
    + text(32, 68, "Open...", fill=WHITE)
    + text(32, 84, "Cascade")
    + text(32, 100, "Exit"), "thMenu")

# thPopupMenu
pictures["thPopupMenu"] = svg(280, 150,
    bevel_out(40, 24, 180, 104, FACE)
    + f'<rect x="44" y="28" width="172" height="16" fill="{BLUE_SEL}"/>'
    + text(52, 40, "Copy", fill=WHITE)
    + text(52, 56, "Paste")
    + f'<line x1="48" y1="64" x2="208" y2="64" stroke="{GRAY}"/>'
    + text(52, 80, "Properties"), "thPopupMenu")

# thMDIClient + child
pictures["thMDIClient"] = svg(420, 260,
    window_frame(12, 10, 396, 240, "MDI Frame")
    + f'<rect x="16" y="54" width="388" height="20" fill="{FACE}"/>'
    + text(24, 68, "File    Windows")
    + bevel_in(16, 74, 388, 170, "#808080")
    + window_frame(36, 90, 200, 130, "thMDIChild")
    + text(48, 140, "Child document"), "thMDIClient")

pictures["thMDIChild"] = svg(320, 200,
    window_frame(16, 16, 288, 168, "thMDIChild")
    + text(32, 56, "MDI child client area"), "thMDIChild")

# thRichEdit (Scintilla)
pictures["thRichEdit"] = svg(380, 180, bevel_in(16, 12, 348, 156, "#1e1e1e")
    + text(24, 32, "#include &quot;thWin32App.h&quot;", fill="#9cdcfe", size=11)
    + text(24, 50, "int main() {", fill="#dcdcdc", size=11)
    + text(24, 68, "    thWin32App app;", fill="#dcdcdc", size=11)
    + text(24, 86, "    return app.Run();", fill="#dcdcdc", size=11)
    + text(24, 104, "}", fill="#dcdcdc", size=11), "thRichEdit Scintilla")

# thStringGrid
pictures["thStringGrid"] = svg(360, 180, bevel_in(16, 12, 328, 156, WHITE)
    + f'<rect x="18" y="14" width="324" height="20" fill="{FACE2}"/>'
    + text(40, 28, "1") + text(120, 28, "2") + text(200, 28, "3") + text(280, 28, "4")
    + "".join(
        f'<line x1="18" y1="{34 + r * 22}" x2="342" y2="{34 + r * 22}" stroke="{GRAY}"/>'
        for r in range(6)
    )
    + "".join(
        f'<line x1="{18 + c * 81}" y1="14" x2="{18 + c * 81}" y2="166" stroke="{GRAY}"/>'
        for c in range(5)
    )
    + text(28, 50, "A1") + text(108, 50, "B1"), "thStringGrid")

# thOpenDialog
pictures["thOpenDialog"] = svg(400, 240,
    window_frame(20, 12, 360, 216, "Open")
    + text(36, 52, "Look in:")
    + bevel_in(100, 40, 200, 20, WHITE)
    + text(108, 54, "Documents")
    + bevel_in(36, 68, 328, 90, WHITE)
    + text(44, 86, "notes.txt")
    + text(44, 102, "main.cpp")
    + text(36, 176, "File name:")
    + bevel_in(110, 164, 180, 20, WHITE)
    + text(118, 178, "notes.txt")
    + bevel_out(300, 162, 64, 24)
    + text(332, 178, "Open", anchor="middle"), "thOpenDialog")

# thImageList
pictures["thImageList"] = svg(300, 100,
    bevel_out(24, 28, 32, 32, WHITE)
    + f'<rect x="28" y="32" width="24" height="24" fill="#4e9a06"/>'
    + bevel_out(64, 28, 32, 32, WHITE)
    + f'<rect x="68" y="32" width="24" height="24" fill="#204a87"/>'
    + bevel_out(104, 28, 32, 32, WHITE)
    + f'<rect x="108" y="32" width="24" height="24" fill="#a40000"/>'
    + text(150, 48, "HIMAGELIST"), "thImageList")

# thFont
pictures["thFont"] = svg(300, 90,
    text(40, 40, "Calibri 9 pt", size=16)
    + text(40, 64, "Applied with WM_SETFONT", size=11, fill=DK), "thFont")

# thFile
pictures["thFile"] = svg(300, 90,
    bevel_out(24, 24, 40, 48, WHITE)
    + f'<path d="M48 24 L64 40 L48 40 Z" fill="{FACE2}" stroke="{GRAY}"/>'
    + text(80, 44, "CreateFile / Read / Write")
    + text(80, 62, "thFile", weight="bold"), "thFile")

# thWin32App
pictures["thWin32App"] = svg(360, 140,
    text(24, 36, "thWin32App::Run()", weight="bold")
    + text(24, 58, "GetMessage / PeekMessage + OnIdle")
    + text(24, 76, "TranslateAccelerator")
    + text(24, 94, "TranslateMDISysAccel / IsDialogMessage")
    + text(24, 112, "TranslateMessage / DispatchMessage"), "thWin32App")

# thAcceleratorTable
pictures["thAcceleratorTable"] = svg(320, 90,
    bevel_out(24, 24, 272, 48)
    + text(40, 44, "Ctrl+S  →  WM_COMMAND")
    + text(40, 62, "CreateAcceleratorTable", size=11, fill=DK), "thAcceleratorTable")

# thWindow base
pictures["thWindow"] = svg(400, 200, window_frame(20, 16, 360, 168, "thWindow")
    + text(36, 56, "Text, Width, Height, X, Y")
    + text(36, 74, "Font, Anchors, Constraints")
    + text(36, 92, "Show / Hide / Enable / Disable")
    + text(36, 110, "PopupMenu, OnDestroy"), "thWindow")

for name, content in pictures.items():
    path = OUT / f"{name}.svg"
    path.write_text(content, encoding="utf-8")
    print(path.name)
