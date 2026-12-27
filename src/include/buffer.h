// Pool allocator and growable buffer from dbg.obj.
#pragma once
#include "context.h"

enum tagMEMPOOL;

struct PooledMemoryAllocatorFreelist {
    PooledMemoryAllocatorFreelist *field_0;   // +0: used by the list walk
    PooledMemoryAllocatorFreelist *next;      // +4: next in the list
    unsigned char used;                        // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;                             // +0xc
    // data starts at +0x10
};

namespace CPPCollectionClasses {

template <class Alloc> struct GrowableBuffer;

template <int N>
class PooledMemoryAllocator {
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL);
    static void Reset();
protected:
    static void *__fastcall AllocBytes(unsigned size);
    friend struct GrowableBuffer<PooledMemoryAllocator<N> >;
};


// Keep the body visible to the LTCG build of Reset: the pool argument is unused.
template<int N>
__declspec(noinline) PooledMemoryAllocatorFreelist *PooledMemoryAllocator<N>::GetFreeListInstance(tagMEMPOOL)
{
    static_assert(N == 0 || N == 4, "unknown debug allocator pool");
    return (PooledMemoryAllocatorFreelist *)(N == 0 ? &tlsContext.freeList690 : &tlsContext.freeList698);
}

// A contiguous buffer that grows on demand.
template <class Alloc>
struct GrowableBuffer {
    void *data;                 // +0
    unsigned length;            // +4: the length of the previous allocation
    unsigned size;              // +8
    unsigned char ownsBuffer;   // +0xc

protected:
    void AllocBuffer(unsigned size, bool zero, bool copy);
    void Grow(unsigned amount);
    void SetSize(unsigned size, bool zero, bool copy);
public:
    void Append(const void *src, unsigned len, void **out);
};

template<int Bytes, class Alloc>
class Buffer : public GrowableBuffer<Alloc> {
    unsigned char storage[Bytes];
public:
    Buffer();
};

template<class T, int N, class Alloc>
class Array : public Buffer<N * sizeof(T), Alloc> {
protected:
    unsigned count;
public:
    Array() : count(0) {}
    void Append(const T &item)
    {
        GrowableBuffer<Alloc>::Append(&item, sizeof(T), 0);
        ++count;
    }
    void Append(const T items[], unsigned n);
};

}

char *__fastcall getmem(unsigned pool, unsigned size);

typedef CPPCollectionClasses::PooledMemoryAllocator<4> PoolAlloc4;
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;
typedef CPPCollectionClasses::GrowableBuffer<PoolAlloc4> DbgGrowableBuffer;
