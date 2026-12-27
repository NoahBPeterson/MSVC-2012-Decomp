// Constructors and small methods of the collection templates (optdbg.obj).
#include "fleet/optdbg_s038.h"
#include "context.h"

// @ 0x101dcc50 exact
PooledMemoryAllocatorFreelist *
CPPCollectionClasses::PooledMemoryAllocator<8>::GetFreeListInstance(tagMEMPOOL)
{
    return &((PooledMemoryAllocatorFreelist &)tlsContext.freeList6a0);
}

// @ 0x101dab90 exact
CPPCollectionClasses::Buffer<0x100, CPPCollectionClasses::PooledMemoryAllocator<8> >::Buffer()
{
    used = 0;
    current = storage;
    flag = false;
    capacity = 0x100;
}

// @ 0x101dabb0 exact
CPPCollectionClasses::Buffer<0x200, CPPCollectionClasses::PooledMemoryAllocator<8> >::Buffer()
{
    used = 0;
    current = storage;
    flag = false;
    capacity = 0x200;
}

// @ 0x101dabd0 exact
CPPCollectionClasses::Buffer<0x700, CPPCollectionClasses::PooledMemoryAllocator<8> >::Buffer()
{
    used = 0;
    current = storage;
    flag = false;
    capacity = 0x700;
}
