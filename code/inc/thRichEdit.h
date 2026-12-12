#pragma once
#include "thWindow.h"

class thRichEdit : public thWindow
{
public:
    enum class eLexer
    {
        none,
        cpp
    };

    enum class eTheme
    {
        dark,
        light
    };

protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    void                    registerClass();
    void                    SetAStyle( int, COLORREF, COLORREF, int, const char *);
    void                    applyCppLexer();
    void                    applyTheme();

    eTheme                  m_theme{ eTheme::dark };

    LRESULT                 onSetText( LPARAM);
    LRESULT                 onContextMenu( WPARAM a_wParam, LPARAM a_lParam);
    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:

    struct StyleId
    {
        static constexpr int Default = 32;
        static constexpr int CppDefault = 0;
        static constexpr int CppComment = 1;
        static constexpr int CppCommentLine = 2;
        static constexpr int CppCommentDoc = 3;
        static constexpr int CppNumber = 4;
        static constexpr int CppWord = 5;
        static constexpr int CppString = 6;
        static constexpr int CppCharacter = 7;
        static constexpr int CppPreprocessor = 9;
        static constexpr int CppOperator = 10;
        static constexpr int CppIdentifier = 11;
    };

    struct StyleSettings
    {
        COLORREF                Foreground{ RGB( 0xD4, 0xD4, 0xD4) };
        COLORREF                Background{ RGB( 0x1E, 0x1E, 0x1E) };
        int                     Size{ 10 };
        bool                    Bold{ false };
        bool                    Italic{ false };
        thString                Font{ TEXT( "Consolas") };
    };

                            thRichEdit() = delete;
                            thRichEdit( thWindow * a_pParent, int a_posX = CW_USEDEFAULT, int a_posY = CW_USEDEFAULT);
                            ~thRichEdit();

    thString                GetText() const;

    void                    SetLexer( eLexer a_lexer);
    eLexer                  GetLexer() const;

    void                    SetTheme( eTheme a_theme);
    eTheme                  GetTheme() const;

    void                    SetStyle( int a_style, const StyleSettings & a_settings);
    StyleSettings           GetStyle( int a_style) const;
    void                    CopyDefaultStyleToAll();
    void                    SetCaretColor( COLORREF a_color);
    COLORREF                GetCaretColor() const;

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
