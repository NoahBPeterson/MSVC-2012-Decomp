// build: ltcg /GS
// @ 0x1018cf00 forced 0,1,4,8,9,7,2,6/10,5,3; speed off; counts entry=1000 bi@9.0=0:0:0 fill; frame align pad
// ModFileHash::AddSourceFile: the offset of a file's record { name, hash length, hash type, hash, pad to 4 }
// in the hash data. The same name with the same hash gives the same record; records of one name are told
// apart by a count in the low half of the map key.
#include "buffer.h"
#include <string.h>

namespace CPPCollectionClasses {

template <class T, int N, class Hash, class Alloc>
class HashedArray {
    struct Row {
        unsigned state, field_4;
        T item;
    };
    Buffer<N * sizeof(Row), Alloc> rows;
    unsigned capacity, count;
    void Add(const T &, unsigned *);
public:
    bool Find(const T &, T *, unsigned *) const;
    void AppendHashed(const T &, unsigned *);
};

template <class K, class V, int N, class Alloc>
struct Map {
    struct Pair {
        K key;
        V value;
    };
    struct PairHash {};
    HashedArray<Pair, N, PairHash, Alloc> table;
    bool Find(const K &, V *) const;
    __forceinline void Add(const K &key, const V &value)
    {
        Pair pair;
        pair.key = key;
        pair.value = value;
        table.AppendHashed(pair, 0);
    }
};

typedef Map<unsigned __int64, unsigned long, 256, PoolAlloc4> TheMap;

template <class T, int N, class Hash, class Alloc>
__declspec(noinline) void HashedArray<T, N, Hash, Alloc>::AppendHashed(const T &item, unsigned *)
{
    unsigned index;
    if (!Find(item, 0, &index))
        Add(item, &index);
}

}

extern "C" unsigned __fastcall DbgAddStringToStringTable(const char *text);
__declspec(noreturn) void __fastcall assert(const unsigned short *text, int line);
extern const unsigned char g_100165a0[];

// The original keeps the one-byte append out of line, count update included.
template <> __declspec(noinline)
void CPPCollectionClasses::Array<unsigned char, 4096, PoolAlloc4>::Append(const unsigned char &item)
{
    CPPCollectionClasses::GrowableBuffer<PoolAlloc4>::Append(&item, 1, 0);
    ++count;
}

namespace DebugInfoClasses {

class ModFileHash : public CPPCollectionClasses::Array<unsigned char, 4096, PoolAlloc4> {
public:
    CPPCollectionClasses::TheMap entries;    // 0x1014
    unsigned long AddSourceFile(const char *name, unsigned char hashLen,
        unsigned char hashType, unsigned char *hash);
};

}

unsigned long DebugInfoClasses::ModFileHash::AddSourceFile(const char *name, unsigned char hashLen,
    unsigned char hashType, unsigned char *hash)
{
    unsigned nameOff = DbgAddStringToStringTable(name);
    unsigned long rec = 0;
    unsigned __int64 key = (unsigned __int64)nameOff << 32;
    unsigned long start;
    for (;; ++key) {
        if (!entries.Find(key, &rec)) {
            start = count;
            if (start & 3)
                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0x1cb);
            Append((const unsigned char *)&nameOff, 4);
            Append(hashLen);
            Append(hashType);
            Append(hash, hashLen);
            Append(g_100165a0, (4 - ((hashLen + 6) & 3)) & 3);
            entries.Add(key, start);
            break;
        }
        const unsigned char *bytes = (const unsigned char *)data;
        start = rec;
        if (bytes[start + 4] == hashLen && bytes[start + 5] == hashType
            && memcmp(&bytes[start + 6], hash, hashLen) == 0)
            break;
    }
    return start;
}
