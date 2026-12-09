#include "check.h"
#include "thTestPump.h"

#include "thWin32App.h"

#include <memory>

void test_lifetime()
{
    HWND hwnd = NULL;

    {
        auto form = std::make_unique< thForm>( nullptr, 0, 0);
        form->Width = 200;
        form->Height = 150;
        hwnd = form->GetHandle();
        CHECK( hwnd != NULL);
        CHECK( IsWindow( hwnd));
        form.reset();
    }

    thTestPump::Drain();
    CHECK( FALSE == IsWindow( hwnd));
}
