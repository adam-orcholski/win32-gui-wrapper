#pragma once

#include <cstdio>
#include <string>

struct TestStats
{
    int passed = 0;
    int failed = 0;
};

inline TestStats g_stats;

inline void check_impl( bool cond, const char * expr, const char * file, int line)
{
    if ( cond)
    {
        ++g_stats.passed;
        return;
    }

    ++g_stats.failed;
    std::fprintf( stderr, "FAIL %s:%d: %s\n", file, line, expr);
}

#define CHECK( cond) check_impl( static_cast< bool>( cond), #cond, __FILE__, __LINE__)

void test_thString();
void test_thObject();
void test_thItemList();
void test_thFile();
void test_thDialogFilter();
void test_thDialogs();
void test_thForm();
void test_thButton();
void test_thCheckBox();
void test_thRadioButton();
void test_thLabel();
void test_thEditBox();
void test_thMemo();
void test_thComboBox();
void test_thListBox();
void test_thListView();
void test_thMenu();
void test_thPopupMenu();
void test_thToolbar();
void test_thStatusBar();
void test_thTooltip();
void test_thProgressBar();
void test_thTrackBar();
void test_thTabControl();
void test_thTreeView();
void test_thImageList();
void test_thGroupBox();
void test_thAnchors();
void test_thMDI();
void test_thMDI_closeChild();
void test_thMDI_destroyClient();
void test_thWin32App();
void test_thRichEdit();
void test_thStringGrid();
void test_lifetime();
