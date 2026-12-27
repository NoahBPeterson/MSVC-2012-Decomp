#include "fleet/optdbg_s039.h"
#include "context.h"

namespace CPPCollectionClasses {

// (also written as 0x101dcc50 in src/optdbg/collections.cpp, exact there; that one counts)
PooledMemoryAllocatorFreelist *PooledMemoryAllocator<8>::GetFreeListInstance(tagMEMPOOL pool)
{
    (void)pool;
    return (PooledMemoryAllocatorFreelist *)((char *)&tlsContext.freeList6a0);
}

} // namespace CPPCollectionClasses
