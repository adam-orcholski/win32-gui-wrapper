#pragma once
#include "thWindow.h"

class thRichEdit : public thWindow
{
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    void                    registerClass();
    void                    SetAStyle( int, COLORREF, COLORREF, int, const char *);
    void                    applyCppLexer();

    LRESULT                 onSetText( LPARAM);
    LRESULT                 onContextMenu( WPARAM a_wParam, LPARAM a_lParam);
    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
    enum class eLexer
    {
        none,
        cpp
    };

                            thRichEdit() = delete;
                            thRichEdit( thWindow * a_pParent, int a_posX = CW_USEDEFAULT, int a_posY = CW_USEDEFAULT);
                            ~thRichEdit();

    thString                GetText() const;

    void                    SetLexer( eLexer a_lexer);
    eLexer                  GetLexer() const;

    bool                    GetReadOnly() const;
    void                    SetReadOnly( bool a_readOnly);

    void                    Undo();
    void                    Redo();
    void                    Cut();
    void                    Copy();
    void                    Paste();
    void                    Clear();
    void                    SelectAll();
    bool                    CanUndo() const;
    bool                    CanRedo() const;
    bool                    CanPaste() const;
    bool                    GetModified() const;
    void                    SetSavePoint();
    void                    EmptyUndoBuffer();
};
