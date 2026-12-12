#pragma once
#include "thTypes.h"
#include "thConfig.h"

#include <functional>

/* Callback event parameters */

struct thEventParams_t
{
    UINT    msg;
    WPARAM  wParam;
    LPARAM  lParam;
};

struct thKeyEvent
{
    UINT            virtualKey;
    LPARAM          keyData;
    thEventParams_t native;
};

struct thMouseEvent
{
    int             x;
    int             y;
    UINT            keys;
    thEventParams_t native;
};

typedef LRESULT thResult_t;

class thObject;

typedef std::function<thResult_t (thObject * const sender, thEventParams_t info)> thEventCallbackFunc_t;
typedef std::function<thResult_t (thObject * const sender, thKeyEvent info)> thKeyEventCallback_t;
typedef std::function<thResult_t (thObject * const sender, thMouseEvent info)> thMouseEventCallback_t;

class thObject
{
protected:
    DWORD                           m_id;   // windows limit this value to WORD size, but DWORD is used for easy limit check
    thString                        m_name; // set in c-tor of last class in derivating chain
private:
    static DWORD                    m_idPool;
public:
                                    thObject();
    virtual                         ~thObject();
};

