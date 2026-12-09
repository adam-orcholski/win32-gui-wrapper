#include "check.h"

#include "thItemList.h"

#include <stdexcept>

namespace
{
    struct DummyParent
    {
    };

    struct DummyItem
    {
        thString name;

        DummyItem( DummyParent &, const thString & a_name) : name( a_name)
        {
        }
    };
}

void test_thItemList()
{
    DummyParent parent;
    thItemList< DummyItem, DummyParent> owned( parent);

    CHECK( owned.GetCount() == 0);

    owned.Add( TEXT( "one"));
    owned.Add( TEXT( "two"));
    owned.Add( TEXT( "three"));
    CHECK( owned.GetCount() == 3);
    CHECK( owned[ 0].name == TEXT( "one"));
    CHECK( owned[ 2].name == TEXT( "three"));

    owned.Remove( 1);
    CHECK( owned.GetCount() == 2);
    CHECK( owned[ 0].name == TEXT( "one"));
    CHECK( owned[ 1].name == TEXT( "three"));

    const size_t before = owned.GetCount();
    owned.Remove( -1);
    owned.Remove( 99);
    CHECK( owned.GetCount() == before);

    bool threw = false;
    try
    {
        ( void)owned[ 99];
    }
    catch ( const std::out_of_range &)
    {
        threw = true;
    }
    CHECK( threw);

    thItemList2< thString> copies;
    thString a = TEXT( "alpha");
    thString b = TEXT( "beta");
    copies.Add( a);
    copies.Add( b);
    CHECK( copies.GetCount() == 2);
    CHECK( copies[ 0] == TEXT( "alpha"));

    copies.Remove( 0);
    CHECK( copies.GetCount() == 1);
    CHECK( copies[ 0] == TEXT( "beta"));

    copies.Remove( -1);
    copies.Remove( 8);
    CHECK( copies.GetCount() == 1);
}
