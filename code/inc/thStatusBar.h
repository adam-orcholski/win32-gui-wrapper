#pragma once
#include "thWindow.h"

#include <vector>

class thStatusBar : public thWindow
{
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thStatusBar() = delete;
                            thStatusBar( thWindow * a_pParent, int a_posX = 0, int a_posY = 0);
                            ~thStatusBar() = default;

    void                    SetParts( const std::vector< int> & a_edges);
    int                     GetPartCount() const;
    void                    SetText( int a_part, const thString & a_text);
    thString                GetText( int a_part) const;
};
