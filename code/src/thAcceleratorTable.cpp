#include "thAcceleratorTable.h"
#include "thConfig.h"

thAcceleratorTable::thAcceleratorTable( ACCEL * a_items, int a_count)
    :
    m_hAccel( nullptr)
{
    TH_ENTER_FUNCTION;

    if (( nullptr == a_items) || ( a_count < 1))
    {
        TH_LEAVE_FUNCTION;
        return;
    }

    this->m_hAccel = CreateAcceleratorTable( a_items, a_count);

    if ( nullptr == this->m_hAccel)
    {
        MSG_ERROR( TEXT( "CreateAcceleratorTable failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thAcceleratorTable::thAcceleratorTable( thAcceleratorTable && a_other) noexcept
    :
    m_hAccel( a_other.m_hAccel)
{
    a_other.m_hAccel = nullptr;
}

thAcceleratorTable & thAcceleratorTable::operator=( thAcceleratorTable && a_other) noexcept
{
    if ( this != &a_other)
    {
        this->Destroy();
        this->m_hAccel = a_other.m_hAccel;
        a_other.m_hAccel = nullptr;
    }

    return *this;
}

thAcceleratorTable::~thAcceleratorTable()
{
    this->Destroy();
}

HACCEL thAcceleratorTable::GetHandle() const
{
    return this->m_hAccel;
}

int thAcceleratorTable::GetCount() const
{
    if ( nullptr == this->m_hAccel)
    {
        return 0;
    }

    return CopyAcceleratorTable( this->m_hAccel, nullptr, 0);
}

void thAcceleratorTable::Destroy()
{
    if ( this->m_hAccel)
    {
        DestroyAcceleratorTable( this->m_hAccel);
        this->m_hAccel = nullptr;
    }
}
