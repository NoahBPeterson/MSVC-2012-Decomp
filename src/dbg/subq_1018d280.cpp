// build: ltcg /Ob1 /EHs-c- /GS
// HashedArray<Map<unsigned __int64, unsigned long, 256, PooledMemoryAllocator<4> >::Pair, 256, PairHash,
// PooledMemoryAllocator<4> >::Find: open addressing over rows of 0x18 bytes; the hash of the 8-byte key picks
// the start row, an occupied row with an equal key is the answer, the first free/deleted row is remembered.
#include "buffer.h"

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
};

template <class T, int N, class Hash, class Alloc>
class HashedArray {
public:
    struct Row {
        unsigned state, field_4;
        T item;
    };
    FixedSizeArray<Row, N, Alloc> rows;
    unsigned count;
public:
    bool Find(const T &, T *, unsigned *) const;
};

typedef Map<unsigned __int64, unsigned long, 256, PooledMemoryAllocator<4> > TheMap;
typedef TheMap::Pair ThePair;
typedef HashedArray<ThePair, 256, TheMap::PairHash, PooledMemoryAllocator<4> > TheArray;

extern "C" __declspec(dllimport) unsigned __cdecl SigForPbCb(const unsigned char *, unsigned, unsigned);

// @ 0x1018d280 forced 0,1,2,5,6,7,14,15,16,18,4,9,10,11,12,3,8,13,17; speed off; counts entry=1000 bi@9.0=0:0:0 fill; reg t198 ecx
bool TheArray::Find(const ThePair &key, ThePair *out, unsigned *idx) const
{
    if (idx) *idx = 0x80000000;
    unsigned hash = SigForPbCb((const unsigned char *)&key, 8, 0);
    unsigned start = hash % rows.count;
    for (unsigned i = start; i < start + rows.count; i++) {
        unsigned j = i % rows.count;
        if (((Row *)rows.data)[j].state == 0x55555555) {
            if (((Row *)rows.data)[j].item == key) {
                if (out) *out = ((Row *)rows.data)[j].item;
                if (idx) *idx = j;
                return true;
            }
        } else {
            if (idx && *idx == 0x80000000) *idx = j;
            if (((Row *)rows.data)[j].state != 0x5a5a5a5a) return false;
        }
    }
    return false;
}

}
