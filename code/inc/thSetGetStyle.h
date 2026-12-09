#pragma once

#include "thTypes.h"
#include "thConfig.h"

#include "thWindow.h"

/*
Generalization of win32 styles.
In this class, each style provided as TMask is of type bool, which can be read, set or clear.
Interacting is supposed to be programmer-friendly thanks to provided operator overloadings.

- TStyleType should be: GWL_EXSTYLE or GWL_STYLE
- TMask is style mask to be used
*/
template <int TStyleType, int TMask>
class thSetGetStyle : public thParam<bool_t>
{
protected:
private:
    const bool_t    getValue(void) const{
        TH_ENTER_FUNCTION;
        bool_t      fResult = false;
        LONG_PTR    lpWindowStyle = 0;

        SetLastError( 0);
        lpWindowStyle = GetWindowLongPtr(this->m_pParent.GetHandle(), TStyleType);

        if ( 0 == lpWindowStyle && 0 != GetLastError()) {
            MSG_WARNING(TEXT("GetWindowLongPtr failed with error: 0x%X"), GetLastError());
        }
        else if (TMask == (lpWindowStyle & TMask)) {
            fResult = true;
        }

        TH_LEAVE_FUNCTION;
        return fResult;
    }
    bool            setValue(bool_t a_fResizeable)
    {
        TH_ENTER_FUNCTION;
        LONG_PTR    lpWindowStyle = 0;
        LONG_PTR    lpResult = 0;

        SetLastError( 0);
        lpWindowStyle = GetWindowLongPtr(this->m_pParent.GetHandle(), TStyleType);

        if ( 0 == lpWindowStyle && 0 != GetLastError()) {
            MSG_WARNING(TEXT("GetWindowLongPtr failed with error: 0x%X"), GetLastError());
            TH_LEAVE_FUNCTION;
            return false;
        }

        if (a_fResizeable) {
            lpWindowStyle |= TMask;
        }
        else {
            lpWindowStyle &= ~TMask;
        }

        SetLastError( 0);
        lpResult = SetWindowLongPtr(this->m_pParent.GetHandle(), TStyleType, lpWindowStyle);

        if ( 0 == lpResult && 0 != GetLastError()) {
            MSG_WARNING(TEXT("SetWindowLongPtr failed with error: 0x%X"), GetLastError());
            TH_LEAVE_FUNCTION;
            return false;
        }

        TH_LEAVE_FUNCTION;
        return true;
    }
public:
    thSetGetStyle() = delete;

    thSetGetStyle(thWindow & a_pParent) : thParam(a_pParent)
    {
    }

    ~thSetGetStyle() = default;

    thSetGetStyle & operator =(const bool_t & a_arg)
    {
        TH_ENTER_FUNCTION;
        thParam<bool_t>::operator=(a_arg);

        TH_LEAVE_FUNCTION;
        return *this;
    }
    operator bool_t() const
    {
        TH_ENTER_FUNCTION;
        bool_t val = thParam<bool_t>::operator bool_t();
        TH_LEAVE_FUNCTION;
        return val;
    }
};
