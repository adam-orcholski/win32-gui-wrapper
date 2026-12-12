#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

void test_thAnchors()
{
    thForm form( nullptr, 0, 0);
    form.Width = 400;
    form.Height = 300;

    thButton stretch( &form, 10, 40);
    stretch.Width = 80;
    stretch.Height = 24;
    stretch.Anchors.Left = true;
    stretch.Anchors.Right = true;
    stretch.Anchors.Top = true;
    stretch.Anchors.Bottom = false;

    thButton unanchoredTop( &form, 10, 80);
    unanchoredTop.Width = 80;
    unanchoredTop.Height = 24;
    unanchoredTop.Anchors.Left = true;
    unanchoredTop.Anchors.Right = false;
    unanchoredTop.Anchors.Top = false;
    unanchoredTop.Anchors.Bottom = true;

    const int oldStretchW = stretch.Width;
    const int oldUnanchoredY = unanchoredTop.Y;

    form.Width = 500;
    form.Height = 380;
    thTestPump::Drain();

    CHECK( stretch.Width > oldStretchW);
    CHECK( unanchoredTop.Y > oldUnanchoredY);
    if ( form.GetHandle())
    {
        form.Destroy();
    }
    thTestPump::Drain();
}
