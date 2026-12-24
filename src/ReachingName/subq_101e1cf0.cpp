// std::_Hash<std::_Umap_traits<std::pair<unsigned long, unsigned long>, tagBV *, ...> >::lower_bound
// from ReachingName.obj; the map's allocator draws from pool 9.
// @ 0x101e1cf0 forced 0,3,4,1,2,5,6,7,8,9,10; inline ?_End@?$_Hash@V?$_Umap_traits@U?$pair@KK@std@@PAUtagBV@@V?$_Uhash_compare@U?$pair@KK@std@@VSymRegPairHash@ReachingNameAnalyzer@ReachingName@@U?$equal_to@U?$pair@KK@std@@@2@@2@V?$UTCPoolAllocator@$08U?$pair@U?$pair@KK@std@@PAUtagBV@@@std@@@@$0A@@std@@@std@@IAE?AV?$_List_unchecked_iterator@V?$_List_val@U?$_List_simple_types@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@@std@@@std@@@2@I@Z no; inline ??9?$_List_unchecked_const_iterator@V?$_List_val@U?$_List_simple_types@U?$pair@$$CBU?$pair@KK@std@@PAUtagBV@@@std@@@std@@@std@@U_Iterator_base0@2@@std@@QBE_NABV01@@Z no; inline ??R?$_Uhash_compare@U?$pair@KK@std@@VSymRegPairHash@ReachingNameAnalyzer@ReachingName@@U?$equal_to@U?$pair@KK@std@@@2@@std@@QBE_NABU?$pair@KK@1@0@Z no; inline ??R?$_Uhash_compare@U?$pair@KK@std@@VSymRegPairHash@ReachingNameAnalyzer@ReachingName@@U?$equal_to@U?$pair@KK@std@@@2@@std@@QBE_NABU?$pair@KK@1@0@Z#2 no; conv ??R?$_Uhash_compare@U?$pair@KK@std@@VSymRegPairHash@ReachingNameAnalyzer@ReachingName@@U?$equal_to@U?$pair@KK@std@@@2@@std@@QBE_NABU?$pair@KK@1@0@Z dead=0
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
