#include "thColor.h"

thColor::thColor( COLORREF a_value)
    :
    m_value( a_value)
{
}

thColor thColor::FromRgb( int a_r, int a_g, int a_b)
{
    return thColor( RGB( a_r, a_g, a_b));
}

int thColor::R() const
{
    return static_cast< int>( GetRValue( this->m_value));
}

int thColor::G() const
{
    return static_cast< int>( GetGValue( this->m_value));
}

int thColor::B() const
{
    return static_cast< int>( GetBValue( this->m_value));
}

COLORREF thColor::Native() const
{
    return this->m_value;
}

bool thColor::operator==( const thColor & a_other) const
{
    return this->m_value == a_other.m_value;
}

bool thColor::operator!=( const thColor & a_other) const
{
    return this->m_value != a_other.m_value;
}
