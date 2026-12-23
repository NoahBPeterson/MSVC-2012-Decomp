// std::_Hash<std::_Umap_traits<std::pair<unsigned long, unsigned long>, tagBV *, ...> >::lower_bound
// from ReachingName.obj; the map's allocator draws from pool 9.
// @ 0x101e1cf0 open 79% inline: the original kept _End, the list iterator operator!= and _Uhash_compare::operator() as calls (cold profile), this build inlines them; forcing all three out of line gets the calls right but leaves a rotated loop and an extra ecx setup
#include <unordered_map>
#include <utility>
#include "pool.h"

struct tagBV;

namespace ReachingName {
class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &p) const
        {
            return p.first + (p.second << 16);
        }
    };
};
}

typedef std::pair<unsigned long, unsigned long> SymRegPair;
typedef std::_Umap_traits<SymRegPair, tagBV *,
    std::_Uhash_compare<SymRegPair, ReachingName::ReachingNameAnalyzer::SymRegPairHash, std::equal_to<SymRegPair> >,
    UTCPoolAllocator<9, std::pair<SymRegPair, tagBV *> >, false> MustOwnershipTraits;

template std::_Hash<MustOwnershipTraits>::iterator
    std::_Hash<MustOwnershipTraits>::lower_bound(const SymRegPair &);
