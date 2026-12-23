// build: /EHs-c-
// Library unordered_map member from dbg.obj.
#include "pool.h"
#include <unordered_map>

namespace Stl {
class ByteStringHash {
public:
    size_t operator()(const char *text) const { return (size_t)text; }
};
struct ByteStringEqualTo {
    bool operator()(const char *left, const char *right) const { return left == right; }
};
}

// The offsets of debug strings, keyed by the string, kept in pool 4.
typedef std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > > StringOffsets;

// The hash table constructor: the list and the bucket array of 8, with the maximum load factor 1.
// @ 0x100fe6c0 open 93% inline: _List_alloc's constructor is inlined here, the original calls it
template class std::unordered_map<const char *, unsigned, Stl::ByteStringHash, Stl::ByteStringEqualTo,
    UTCPoolAllocator<4, std::pair<const char *, unsigned> > >;
