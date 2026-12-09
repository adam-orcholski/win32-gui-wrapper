#pragma once
#include "thWindow.h"

class thProgressBar : public thWindow
{
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;
    bool_t                  m_marquee{ false};

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thProgressBar() = delete;
                            thProgressBar( thWindow * a_pParent, int a_posX = 0, int a_posY = 0);
                            ~thProgressBar() = default;

    void                    SetRange( int a_min, int a_max);
    int                     GetMin() const;
    int                     GetMax() const;
    void                    SetPosition( int a_position);
    int                     GetPosition() const;
    void                    SetMarquee( bool_t a_on, int a_updateMs = 30);
    bool_t                  GetMarquee() const;
};
