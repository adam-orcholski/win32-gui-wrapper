#include "thMDIClient.h"
#include "thForm.h"

/* Defines */
#define CLASS_NAME TEXT("thMDIClient")
#define WIN32_CLASS_NAME TEXT("MDICLIENT")
#define DEFAULT_TEXT TEXT("Caption")

#define DEFAULT_WIDTH  200
#define DEFAULT_HEIGHT 200

/* Local Memory */
int thMDIClient::m_indexPool = 1;

/* Prototypes */
LRESULT CALLBACK ChildWindProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

thMDIClient::thMDIClient( thForm * a_pParent, int a_posX, int a_posY)
    : thWindow(a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;
    BOOL fResult = FALSE;
    this->m_name = CLASS_NAME;

    //this->Events = { 0 };
    CLIENTCREATESTRUCT cs = { 0 };
    cs.idFirstChild = TH_ID_MDI_FIRSTCHILD;

    this->m_sWindowArgs.dwExStyle =     WS_EX_CLIENTEDGE; //WS_EX_CLIENTEDGE
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_VSCROLL | WS_HSCROLL;
    this->m_sWindowArgs.nWidth =        DEFAULT_WIDTH;
    this->m_sWindowArgs.nHeight =       DEFAULT_HEIGHT;
    this->m_sWindowArgs.hMenu =         0;//this->m_id;
    this->m_sWindowArgs.lpParam =       &cs;

    this->create();

    if ( a_pParent)
    {
        if ( a_pParent->m_hMDIClient)
        {
            MSG_ERROR( TEXT( "thForm already has an MDI client; only one MDICLIENT per frame is used"));
        }
        else
        {
            a_pParent->m_hMDIClient = this->m_hWinHandle;
            this->m_hRegisteredClient = this->m_hWinHandle;
        }
    }

    fResult = SetWindowSubclass(this->m_hWinHandle, ChildWindProc, 0, (DWORD_PTR)this);

    if ( FALSE == fResult)
    {
        MSG_ERROR(TEXT("SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

void thMDIClient::clearFormClient()
{
    thForm * parent = dynamic_cast< thForm *>( this->m_pParent);

    if ( parent && this->m_hRegisteredClient && ( parent->m_hMDIClient == this->m_hRegisteredClient))
    {
        parent->m_hMDIClient = nullptr;
    }

    this->m_hRegisteredClient = NULL;
}

LRESULT thMDIClient::onDestroy()
{
    this->clearFormClient();
    return thWindow::onDestroy();
}

thMDIClient::~thMDIClient()
{
    TH_ENTER_FUNCTION;

    this->clearFormClient();

    TH_LEAVE_FUNCTION;
}

int thMDIClient::getDebugIndex()
{
    TH_ENTER_FUNCTION;
    int dReturn = this->m_indexPool;
    this->m_indexPool++;
    TH_LEAVE_FUNCTION;
    return dReturn;
}

void thMDIClient::Cascade()
{
    SendMessage(this->m_hWinHandle, WM_MDICASCADE, 0, 0);
}

void thMDIClient::TileHorizontal()
{
    SendMessage(this->m_hWinHandle, WM_MDITILE, MDITILE_HORIZONTAL, 0);
}

void thMDIClient::TileVertical()
{
    SendMessage(this->m_hWinHandle, WM_MDITILE, MDITILE_VERTICAL, 0);
}

void thMDIClient::ArrangeIcons()
{
    SendMessage(this->m_hWinHandle, WM_MDIICONARRANGE, 0, 0);
}