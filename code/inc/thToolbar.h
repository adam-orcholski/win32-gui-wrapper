#pragma once
#include "thWindow.h"
#include "thForm.h"

#include <memory>

class thForm;
class thToolbar;
class thToolbarItem;
class thImageList;

class thToolbarText
{
public:
                                thToolbarText() = delete;
                                thToolbarText( thToolbarItem & a_parent);
                                ~thToolbarText();

    void                        operator=( thString);

private:
    thToolbarItem &             m_parent;
};

class thToolbarItem : public thObject
{
    friend class                thToolbarItemList;
    friend class                thToolbarText;
    friend class                thToolbar;
public:
                                thToolbarItem() = delete;
                                thToolbarItem( thToolbar & a_parent, int a_index, bool a_separator);
                                ~thToolbarItem();

    thToolbarText               Text;

    thEventCallbackFunc_t       OnClick{ nullptr};

    bool                        IsSeparator() const;
    int                         GetImageIndex() const;
    void                        SetImageIndex( int a_index);
    bool                        GetEnabled() const;
    void                        SetEnabled( bool a_enabled);
    bool                        GetChecked() const;
    void                        SetChecked( bool a_checked);

private:
    thToolbar &                 m_parent;
    static int                  m_indexPool;

    TBBUTTON                    m_data;
    TBBUTTONINFO                m_changedata;

    thString                    m_text;
    bool                        m_separator{ false};

    LRESULT                      processCommandMessage( UINT, WPARAM, LPARAM);
    LRESULT                      processNotifyMessage( UINT, WPARAM, LPARAM);
};

class thToolbarItemList
{
    friend class                thToolbar;
public:
                                 thToolbarItemList() = delete;
                                 thToolbarItemList( thToolbar & a_parent);
                                 ~thToolbarItemList();

    void                         Add( thString);
    void                         Insert( uint32_t a_index, thString);
    void                         Remove( uint32_t a_index);
    size_t                       Size();
    int                          LastIndex;

    thToolbarItem * const        operator[]( uint32_t);

private:
    thToolbar &                  m_parent;
    std::vector< std::unique_ptr< thToolbarItem>> m_items;

    thToolbarItem *              findItemById( WORD);
};

class thToolbar : public thWindow
{
    friend class        thToolbarItem;
    friend class        thToolbarText;
public:
                        thToolbar() = delete;
                        thToolbar( thWindow * a_pParent, int a_posX = CW_USEDEFAULT, int a_posY = CW_USEDEFAULT);
    virtual             ~thToolbar();

    thToolbarItemList   Items;

    void                SetImageList( thImageList * a_list);

protected:
    virtual int         getDebugIndex();

private:
    static int          m_indexPool;

    LRESULT             processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT             processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
};
