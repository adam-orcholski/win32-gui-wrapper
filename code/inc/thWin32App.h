#pragma once
#include "thWin32Logger.h"
#include "thWindow.h"
#include "thAcceleratorTable.h"
#include "thForm.h"
#include "thButton.h"
#include "thGroupBox.h"
#include "thRadioButton.h"
#include "thCheckBox.h"
#include "thMenu.h"
#include "thPopupMenu.h"
#include "thLabel.h"
#include "thComboBox.h"
#include "thToolbar.h"
#include "thStatusBar.h"
#include "thTooltip.h"
#include "thProgressBar.h"
#include "thTrackBar.h"
#include "thTabControl.h"
#include "thTreeView.h"
#include "thMessageBox.h"
#include "thColor.h"
#include "thMDIClient.h"
#include "thMDIChild.h"
#include "thEditBox.h"
#include "thCommonDialog.h"
#include "thFile.h"
#include "thMemo.h"
#include "thRichEdit.h"
#include "thStringGrid.h"
#include "thListView.h"
#include "thListBox.h"
#include "thImageList.h"

#include <functional>
#include <vector>

// Class abstracting the application, which provide implementation of the main loop.
class thWin32App
{
    friend class thForm;
public:
                 thWin32App() = default;
    virtual      ~thWin32App() = default;

    thAcceleratorTable      Accelerators;
    std::function< int()>   OnIdle;

    virtual void Terminate( int a_nExitCode = 0) final;
    virtual int  Run() final;

private:
    static std::vector< thForm *> s_forms;

    static void  registerForm( thForm * a_form);
    static void  unregisterForm( thForm * a_form);

    void         translateMessage( MSG & a_message);
};

