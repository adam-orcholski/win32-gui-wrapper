#pragma once
#include "thWindow.h"
#include "thListBoxItems.h"

class thListBox : public thWindow
{
public:
    enum class eSelectMode
    {
        single,     // default
        multiple,   // LBS_MULTIPLESEL
        extended    // LBS_EXTENDEDSEL
    };

protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    LRESULT                 processCommandMessage(HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage(HWND, UINT, WPARAM, LPARAM);
public:
                            thListBox() = delete;
                            thListBox( thWindow * a_pParent, int a_posX = CW_USEDEFAULT, int a_posY = CW_USEDEFAULT, eSelectMode a_selectMode = eSelectMode::single);
                            ~thListBox();

    eSelectMode             GetSelectMode() const;
    bool                    GetSelected( int a_index) const;
    void                    SetSelected( int a_index, bool a_selected);
    int                     GetSelectedCount() const;

    thListBoxItems          Items;

    // User has double-clicked an item in a list box.
    thEventCallbackFunc_t   OnDoubleClicked{nullptr};

    // Listbox lost focus
    thEventCallbackFunc_t   OnKillFocus{nullptr};

    // user has canceled the selection in a list box
    thEventCallbackFunc_t   OnItemSelectedCancel{nullptr};

    // selection in a list box has changed as a result of user input
    thEventCallbackFunc_t   OnSelectionChange{nullptr};

    // list box has received the keyboard focus
    thEventCallbackFunc_t   OnSetFocus{nullptr};
};

