#pragma once
#include "thWindow.h"

class thEditBox : public thWindow
{
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    LRESULT                 processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam);
    LRESULT                 processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam);
    virtual LRESULT         onKeyDown(  WPARAM a_wParam, LPARAM a_lParam);
public:
                            thEditBox() = delete;
                            thEditBox( thWindow * a_pParent, int a_posX = CW_USEDEFAULT, int a_posY = CW_USEDEFAULT);
                            ~thEditBox() = default;

    void                    SetCaretPosition( uint32_t a_u32Position);

    bool                    GetReadOnly() const;
    void                    SetReadOnly( bool a_readOnly);

    bool                    GetPassword() const;
    void                    SetPassword( bool a_password);

    uint32_t                GetMaxLength() const;
    void                    SetMaxLength( uint32_t a_maxLength);

    void                    GetSelection( uint32_t & a_start, uint32_t & a_end) const;
    void                    SetSelection( uint32_t a_start, uint32_t a_end);

    thEventCallbackFunc_t   OnKeyDown{ nullptr};
};
