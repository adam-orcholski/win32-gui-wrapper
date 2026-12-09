#pragma once
#include "thWindow.h"

class thTrackBar : public thWindow
{
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processScrollMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thTrackBar() = delete;
                            thTrackBar( thWindow * a_pParent, int a_posX = 0, int a_posY = 0);
                            ~thTrackBar() = default;

    void                    SetRange( int a_min, int a_max);
    int                     GetMin() const;
    int                     GetMax() const;
    void                    SetPosition( int a_position);
    int                     GetPosition() const;

    thEventCallbackFunc_t   OnChange{ nullptr};
};
