#pragma once
#include "thWindow.h"

class thMemo : public thWindow
{
protected:
    virtual int             getDebugIndex();
    virtual LRESULT         onKeyDown( WPARAM, LPARAM);
private:
    static int              m_indexPool;

    LRESULT                 processCommandMessage(HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage(HWND, UINT, WPARAM, LPARAM);

public:
                            thMemo() = delete;
                            thMemo(thWindow * a_pParent, int a_posX = CW_USEDEFAULT, int a_posY = CW_USEDEFAULT);
                            ~thMemo();

    void                    ScrollDown();

    bool                    GetReadOnly() const;
    void                    SetReadOnly( bool a_readOnly);

    uint32_t                GetMaxLength() const;
    void                    SetMaxLength( uint32_t a_maxLength);

    void                    GetSelection( uint32_t & a_start, uint32_t & a_end) const;
    void                    SetSelection( uint32_t a_start, uint32_t a_end);

    thKeyEventCallback_t    OnKeyDown{ nullptr};
};
