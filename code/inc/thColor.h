#pragma once
#include "thTypes.h"

class thColor
{
private:
    COLORREF                m_value{ 0};
public:
                            thColor() = default;
    explicit                thColor( COLORREF a_value);

    static thColor          FromRgb( int a_r, int a_g, int a_b);

    int                     R() const;
    int                     G() const;
    int                     B() const;
    COLORREF                Native() const;

    bool                    operator==( const thColor & a_other) const;
    bool                    operator!=( const thColor & a_other) const;
};
