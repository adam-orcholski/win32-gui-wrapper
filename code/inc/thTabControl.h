#pragma once
#include "thWindow.h"

#include <memory>
#include <vector>

class thTabControl;

class thTabPage : public thWindow
{
    friend class thTabControl;
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thTabPage() = delete;
                            thTabPage( thTabControl * a_pParent, const thString & a_caption);
                            ~thTabPage() = default;
};

class thTabControl : public thWindow
{
protected:
    virtual int             getDebugIndex();
    virtual LRESULT         onResize( HWND, WPARAM, LPARAM);
private:
    static int              m_indexPool;
    std::vector< std::unique_ptr< thTabPage>> m_pages;

    void                    layoutPages();
    void                    showSelectedPage();

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thTabControl() = delete;
                            thTabControl( thWindow * a_pParent, int a_posX = 0, int a_posY = 0);
                            ~thTabControl() = default;

    thTabPage *             AddPage( const thString & a_caption);
    void                    RemovePage( int a_index);
    thTabPage *             GetPage( int a_index) const;
    int                     GetPageCount() const;
    void                    SetCurrentPage( int a_index);
    int                     GetCurrentPage() const;

    thEventCallbackFunc_t   OnChange{ nullptr};
};
