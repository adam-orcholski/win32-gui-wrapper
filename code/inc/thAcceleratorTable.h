#pragma once
#include "thTypes.h"

// Accelerator table built from a C++ ACCEL array (CreateAcceleratorTable).
// Empty until constructed with entries. Move-only; the HACCEL is owned.
class thAcceleratorTable
{
public:
                            thAcceleratorTable() = default;
                            thAcceleratorTable( ACCEL * a_items, int a_count);
                            thAcceleratorTable( thAcceleratorTable && a_other) noexcept;
    thAcceleratorTable &    operator=( thAcceleratorTable && a_other) noexcept;
                            ~thAcceleratorTable();

                            thAcceleratorTable( const thAcceleratorTable &) = delete;
    thAcceleratorTable &    operator=( const thAcceleratorTable &) = delete;

    HACCEL                  GetHandle() const;
    int                     GetCount() const;
    void                    Destroy();

private:
    HACCEL                  m_hAccel{ nullptr};
};
