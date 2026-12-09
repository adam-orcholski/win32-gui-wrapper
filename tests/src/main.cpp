#include "check.h"

#include <cstdio>

int main()
{
    struct NamedTest
    {
        const char * name;
        void ( *fn)();
    };

    const NamedTest tests[] = {
        { "thObject", test_thObject }, // first: ID pool starts at ID_POOL_START
        { "thString", test_thString },
        { "thItemList", test_thItemList },
        { "thFile", test_thFile },
        { "thDialogFilter", test_thDialogFilter },
    };

    for ( const NamedTest & t : tests)
    {
        std::printf( "== %s ==\n", t.name);
        t.fn();
    }

    std::printf( "%d passed, %d failed\n", g_stats.passed, g_stats.failed);
    return g_stats.failed ? 1 : 0;
}
