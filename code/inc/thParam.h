#pragma once

#include "thTypes.h"
#include "thConfig.h"

class thWindow;

/*
    http://stackoverflow.com/questions/4122214/why-operator-doesnt-get-inherited-from-a-template-class
*/
template <typename T>
class thParam
{
    // share setParent
    friend class    thWindow;
    friend class    thForm;
    friend class    thButton;
protected:
    thWindow &      m_pParent;
    bool            m_ok{ true};
    DWORD           m_lastError{ 0};

    inline virtual const T getValue(void) const = 0;
    inline virtual bool    setValue(T) = 0;

private:
public:
    thParam() = delete;

    thParam(thWindow & a_pParent) : m_pParent(a_pParent)
    {
    }

    virtual ~thParam() = default;

    bool Ok() const
    {
        return this->m_ok;
    }

    DWORD LastError() const
    {
        return this->m_lastError;
    }

    inline thParam & operator=(const T & a_arg)
    {
        this->m_ok = this->setValue(a_arg);
        this->m_lastError = this->m_ok ? 0 : GetLastError();

        return *this;
    }
    inline thParam & operator=(const thParam & a_arg)
    {
        T newVal = a_arg.getValue();
        this->m_ok = this->setValue(newVal);
        this->m_lastError = this->m_ok ? 0 : GetLastError();
 
        return *this;
    }
 
    inline T  operator+(const T & a_arg)
    {
        T val = this->getValue() + a_arg;
        return  val;
    }

    inline thParam & operator+=(const T & a_arg)
    {
        T newValue = this->getValue() + a_arg;
 
        this->m_ok = this->setValue(newValue);
        this->m_lastError = this->m_ok ? 0 : GetLastError();
 
        return *this;
    }
 
    inline thParam & operator-=(const T & a_arg)
    {
        T newValue = this->getValue() - a_arg;
 
        this->m_ok = this->setValue(newValue);
        this->m_lastError = this->m_ok ? 0 : GetLastError();
 
        return *this;
    }
 
    inline operator T() const
    {
        T returnValue = getValue();
        return returnValue;
    }
};
