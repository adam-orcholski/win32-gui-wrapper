#include "check.h"

#include "thString.h"

void test_thString()
{
    CHECK( WStringToString( L"").empty());
    CHECK( StringToWString( "").empty());

    CHECK( WStringToString( L"hello") == "hello");
    CHECK( StringToWString( "hello") == L"hello");

    const std::wstring wide = L"caf\u00E9";
    const std::string  utf8 = WStringToString( wide);
    CHECK( StringToWString( utf8) == wide);
    CHECK( utf8.size() > 4);
}
