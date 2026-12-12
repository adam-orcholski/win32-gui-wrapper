#pragma once
#include "thWindow.h"

#include <memory>
#include <vector>

class thImageList;
class thTreeView;

class thTreeViewNode
{
    friend class thTreeView;
private:
    thTreeView &            m_tree;
    HTREEITEM               m_handle;
public:
                            thTreeViewNode() = delete;
                            thTreeViewNode( thTreeView & a_tree, HTREEITEM a_handle);

    thTreeViewNode *        Add( const thString & a_text);
    void                    SetText( const thString & a_text);
    thString                GetText() const;
    void                    SetImageIndex( int a_index);
};

class thTreeView : public thWindow
{
    friend class thTreeViewNode;
protected:
    virtual int             getDebugIndex();
private:
    static int              m_indexPool;
    std::vector< std::unique_ptr< thTreeViewNode>> m_nodes;

    thTreeViewNode *        insertNode( const thString & a_text, HTREEITEM a_parent);
    thTreeViewNode *        findNode( HTREEITEM a_handle) const;
    void                    collectHandles( HTREEITEM a_item, std::vector< HTREEITEM> & a_out) const;

    LRESULT                 processCommandMessage( HWND, UINT, WPARAM, LPARAM);
    LRESULT                 processNotifyMessage( HWND, UINT, WPARAM, LPARAM);
public:
                            thTreeView() = delete;
                            thTreeView( thWindow * a_pParent, int a_posX = 0, int a_posY = 0);
                            ~thTreeView() = default;

    thTreeViewNode *        Add( const thString & a_text);
    void                    Remove( thTreeViewNode * a_node);
    int                     GetCount() const;
    thTreeViewNode *        GetSelected() const;
    void                    SetImageList( thImageList * a_list);

    thEventCallbackFunc_t   OnSelect{ nullptr};
};
