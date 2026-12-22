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

}
