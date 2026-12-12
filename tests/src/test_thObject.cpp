#include "check.h"

#include "thObject.h"
#include "thConfig.h"

namespace
{
    class Probe : public thObject
    {
    public:
        DWORD Id() const
        {
            return m_id;
        }
    };
}

void test_thObject()
{
    Probe first;
    Probe second;
    Probe third;

    CHECK( first.Id() == ID_POOL_START);
    CHECK( second.Id() == ID_POOL_START + 1);
    CHECK( third.Id() == ID_POOL_START + 2);
    CHECK( first.Id() != second.Id());
    CHECK( second.Id() != third.Id());
}
