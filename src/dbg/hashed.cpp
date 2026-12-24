// build: ltcg /Ob1 /EHs-c- /GS
// HashedArray template from dbg.obj.
#include "buffer.h"
#include <string.h>
#include <new>

namespace CPPCollectionClasses {

template <class K, class V, int N, class Alloc>
struct Map {
    struct Pair {
        K key;
        V value;
        bool operator==(const Pair &other) const;
    };
    struct PairHash {};
};

template <class T, int N, class Alloc>
class FixedSizeArray : public Buffer<N * sizeof(T), Alloc> {
public:
    unsigned count;
    FixedSizeArray(unsigned n, bool zero);
    void SetSize(unsigned n, bool zero, bool copy);
    void ZeroAll();
};

template <class T, int N, class Hash, class Alloc>
class HashedArray {
public:
    struct Row {
        unsigned state, field_4;
        T item;
    };
private:
    void ExtendTable(unsigned newSize);
    void Add(const T &, unsigned *);
    FixedSizeArray<Row, N, Alloc> rows;
    unsigned count;
public:
    HashedArray();
    bool Find(const T &, T *, unsigned *) const;
    void AppendHashed(const T &, unsigned *);
};

typedef Map<unsigned __int64, unsigned long, 256, PooledMemoryAllocator<4> > TheMap;
typedef TheMap::Pair ThePair;
typedef HashedArray<ThePair, 256, TheMap::PairHash, PooledMemoryAllocator<4> > TheArray;

// Keep the buffer.cpp specialization visible for the unused copy argument.
void DbgGrowableBuffer::SetSize(unsigned bytes, bool zero, bool)
{
    if (size < bytes) {
        AllocBuffer(bytes, zero, false);
        length = bytes;
    }
}

// @ 0x100fe3e0 forced 0,2,4,5/3,1
void FixedSizeArray<TheArray::Row, 256, PoolAlloc4>::SetSize(unsigned n, bool zero, bool copy)
{
    unsigned bytes = n * sizeof(TheArray::Row);
    if (bytes > size)
        DbgGrowableBuffer::SetSize(bytes, zero, copy);
    else {
        if (zero)
            memset(data, 0, bytes);
        length = bytes;
    }
    count = n;
}

// The linked specialization always allocates uninitialized rows.
// @ 0x100fe570 forced frame align pad
FixedSizeArray<TheArray::Row, 256, PoolAlloc4>::FixedSizeArray(unsigned n, bool)
    : count(0)
{
    SetSize(n, false, false);
}

// No caller of this specialization requests the resulting index.
// @ 0x1018d510 forced frame align on
void TheArray::AppendHashed(const ThePair &item, unsigned *)
{
    unsigned index;
    if (!Find(item, 0, &index))
        Add(item, &index);
}

// @ 0x1018d350 forced 0,1,2,4,3
bool ThePair::operator==(const ThePair &other) const
{
    return key == other.key;
}

// @ 0x100fe5a0 exact
void FixedSizeArray<TheArray::Row, 256, PoolAlloc4>::ZeroAll()
{
    memset(data, 0, count * sizeof(TheArray::Row));
}

// @ 0x100fe540 exact
TheArray::HashedArray() : rows(256, false), count(0)
{
    rows.ZeroAll();
    count = 0;
}

// The original link saw AppendHashed's address taken, so its callers still pass
// the unused index argument.
void (TheArray::*g_appendHashed)(const ThePair &, unsigned *) = &TheArray::AppendHashed;

// @ 0x101be860 forced speed off; counts entry=0 bi@13.0=0:0:0 fill; frame align pad
void TheArray::ExtendTable(unsigned newSize)
{
    FixedSizeArray<Row, 256, PoolAlloc4> old(rows.count, false);
    memcpy(old.data, rows.data, rows.count * sizeof(Row));
    rows.SetSize(newSize, true, false);
    count = 0;
    for (unsigned i = 0; i < old.count; ++i) {
        Row &row = ((Row *)old.data)[i];
        if (row.state == 0x55555555)
            AppendHashed(row.item, 0);
    }
    if (old.ownsBuffer && old.data)
        ((PooledMemoryAllocatorFreelist *)old.data)[-1].used = 0;
}

}

namespace DebugInfoClasses {
class ModFileHash : public CPPCollectionClasses::Array<unsigned char, 4096, PoolAlloc4> {
    CPPCollectionClasses::TheArray entries;
public:
    __forceinline ModFileHash() {}
};
}

template<int Pool, class T> T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

// @ 0x100fe500 forced 0,1,3,2
template DebugInfoClasses::ModFileHash *Allocate<5, DebugInfoClasses::ModFileHash>();
