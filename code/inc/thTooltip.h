#pragma once
#include "thWindow.h"

#include <map>

class thTooltip : public thWindow
{
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    std::map< HWND, thString> m_texts;

    void                    fillToolInfo( TOOLINFO & a_info, thWindow * a_window) const;

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thTooltip() = delete;
                            thTooltip( thWindow * a_pParent);
                            ~thTooltip() = default;

    void                    AddTool( thWindow * a_window, const thString & a_text);
    void                    SetText( thWindow * a_window, const thString & a_text);
    thString                GetText( thWindow * a_window) const;
    void                    RemoveTool( thWindow * a_window);
};
