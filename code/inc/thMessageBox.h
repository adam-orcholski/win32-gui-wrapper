#pragma once
#include "thTypes.h"

class thWindow;

class thMessageBox
{
public:
    enum class eButtons
    {
        ok,
        okCancel,
        yesNo,
        yesNoCancel,
        retryCancel,
        abortRetryIgnore
    };

    enum class eResult
    {
        none,
        ok,
        cancel,
        abort,
        retry,
        ignore,
        yes,
        no
    };

    static eResult          Show(
                                thWindow * a_parent,
                                const thString & a_text,
                                const thString & a_caption,
                                eButtons a_buttons = eButtons::ok);
};
