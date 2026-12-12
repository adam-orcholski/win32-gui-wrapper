#include "check.h"

#include <cstdio>

#pragma comment( linker, "/manifestdependency:\"type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' \
language='*'\"")

int main()
{
    struct NamedTest
    {
        const char * name;
        void ( *fn)();
    };

    const NamedTest tests[] = {
        { "thObject", test_thObject }, // first: ID pool starts at ID_POOL_START
        { "thString", test_thString },
        { "thItemList", test_thItemList },
        { "thFile", test_thFile },
        { "thDialogFilter", test_thDialogFilter },
        { "thDialogs", test_thDialogs },
        { "thForm", test_thForm },
        { "thButton", test_thButton },
        { "thCheckBox", test_thCheckBox },
        { "thRadioButton", test_thRadioButton },
        { "thLabel", test_thLabel },
        { "thEditBox", test_thEditBox },
        { "thMemo", test_thMemo },
        { "thComboBox", test_thComboBox },
        { "thListBox", test_thListBox },
        { "thListView", test_thListView },
        { "thMenu", test_thMenu },
        { "thPopupMenu", test_thPopupMenu },
        { "thToolbar", test_thToolbar },
        { "thStatusBar", test_thStatusBar },
        { "thTooltip", test_thTooltip },
        { "thProgressBar", test_thProgressBar },
        { "thTrackBar", test_thTrackBar },
        { "thTabControl", test_thTabControl },
        { "thTreeView", test_thTreeView },
        { "thImageList", test_thImageList },
        { "thGroupBox", test_thGroupBox },
        { "thAnchors", test_thAnchors },
        { "thMDI", test_thMDI },
        { "thMDI close child", test_thMDI_closeChild },
        { "thMDI destroy client", test_thMDI_destroyClient },
        { "thWin32App", test_thWin32App },
        { "thRichEdit", test_thRichEdit },
        { "thStringGrid", test_thStringGrid },
        { "lifetime", test_lifetime },
    };

    for ( const NamedTest & t : tests)
    {
        std::printf( "== %s ==\n", t.name);
        t.fn();
    }

    std::printf( "%d passed, %d failed\n", g_stats.passed, g_stats.failed);
    return g_stats.failed ? 1 : 0;
}
