// @ 0x1018cbb0 exact
// Library _Hash members from dbg.obj.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa8f9), which is what the comparison knows it by.
#define _Nil_obj g_103fa8f9
#include "pool.h"
#include <unordered_map>
#include <utility>

namespace Stl {
class ByteStringHash { public: unsigned operator()(const char *) const; };
struct ByteStringEqualTo { bool operator()(const char *, const char *) const; };
}
typedef std::_Umap_traits<const char *, unsigned int,
    std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> StringOffsetTraits;
template class std::_Hash<StringOffsetTraits>;
