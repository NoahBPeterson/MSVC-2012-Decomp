// build: ltcg /Ob1 /EHs-c-
#include "buffer.h"
#include <string.h>
#include <new>
#pragma intrinsic(strlen)

namespace Stl {
    class ByteStringHash;
    struct ByteStringEqualTo;
}
template <int Pool, class T> class UTCPoolAllocator {};

namespace std {
template <class K, class V> struct pair {
    K first;
    V second;
    pair(K k, V v) : first(k), second(v) {}
};
template <class K, class H, class Keq> class _Uhash_compare {};
template <class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template <class Traits> class _Hash {
public:
    // The real constructor ignores its empty comparator and allocator references.
    // Keep its body visible so LTCG drops their setup, as the original does.
    __declspec(noinline)
    _Hash(const _Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo> &,
          const UTCPoolAllocator<4, pair<const char *, unsigned> > &)
    {
        field_0[0] = 0;
    }
    char field_0[0x20];
};
}

typedef std::_Hash<std::_Umap_traits<const char *, unsigned, std::_Uhash_compare<const char *, Stl::ByteStringHash,
                                     Stl::ByteStringEqualTo>, UTCPoolAllocator<4, std::pair<const char *, unsigned> >,
                                     false> > StringOffsets;

class StringOffsetMap {
    StringOffsets offsets;
public:
    __forceinline StringOffsetMap()
        : offsets(std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>(),
                  UTCPoolAllocator<4, std::pair<const char *, unsigned> >())
    {
    }
    unsigned Lookup(const char *) const;
    void Insert(const char *, unsigned);
};

namespace CPPCollectionClasses {

template<class Alloc>
class StringTable : public Array<char, 4096, Alloc> {
    StringOffsetMap offsets;
protected:
    bool Find(const char *, unsigned *) const;
    unsigned Add(const char *);
public:
    StringTable();
    unsigned AddString(const char *);
};

// @ 0x100fef80 exact
StringTable<PoolAlloc4>::StringTable()
{
    char c = 0;
    this->Append(&c, 1);
}

// @ 0x1018d0a0 forced 0,2,3,1
bool StringTable<PoolAlloc4>::Find(const char *text, unsigned *offset) const
{
    unsigned pos = offsets.Lookup(text);
    if (pos == ~0u)
        return false;
    *offset = pos;
    return true;
}

// @ 0x1018d3b0 forced frame align pad
unsigned StringTable<PoolAlloc4>::Add(const char *text)
{
    unsigned pos = count;
    Append(text, strlen(text) + 1);
    offsets.Insert((const char *)data + pos, pos);
    return pos;
}

// @ 0x1018d070 forced 0,1,3,2
unsigned StringTable<PoolAlloc4>::AddString(const char *text)
{
    // The address passed to Find is the upper word of an eight-byte stack slot.
    unsigned slots[2];
    unsigned &pos = slots[1];
    pos = 0;
    if (Find(text, &pos))
        return pos;
    return Add(text);
}

}

typedef CPPCollectionClasses::StringTable<PoolAlloc4> DebugStrings;

template<int Pool, class T> T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

// @ 0x100fefe0 forced frame align pad
template DebugStrings *Allocate<5, DebugStrings>();

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
struct DebugState {
    char field_0[0x37c];
    DebugStrings *strings;
};
extern __declspec(thread) DebugState *tls_850;

// @ 0x1018d020 forced frame align on; reg t132 eax
extern "C" unsigned __fastcall DbgAddStringToStringTable(const char *text)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned pos = tls_850->strings->AddString(text);
    lock->Release();
    return pos;
}
