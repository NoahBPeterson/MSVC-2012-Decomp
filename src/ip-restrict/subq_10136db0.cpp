// @ 0x10136db0 forced 0,7,1,3,4,5,6,8,13,14,10,12,2,9,11; conv ??R?$less@K@std@@QBE_NABK0@Z dead=0
// Library map member from ip-restrict.obj:
// std::_Tree<std::_Tmap_traits<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *,
//     std::less<unsigned long>, UTCPoolAllocator<45, std::pair<unsigned long,
//     InterProceduralRestrictAnalysis::RestrictnessNode *> >, false> >::_Eqrange
// The comparison of two keys stays out of line in the original (the call carries the
// ICF-folded less<unsigned int> name).
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }

namespace std {
template<> struct less<unsigned long> {
    __declspec(noinline) bool operator()(const unsigned long &left, const unsigned long &right) const;
};
}
bool std::less<unsigned long>::operator()(const unsigned long &left,
    const unsigned long &right) const
{
    return left < right;
}

typedef std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > > RestrictNodeMap;

typedef std::_Tmap_traits<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *,
    std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> >, false>
    RestrictNodeTraits;

template class std::_Tree<RestrictNodeTraits>;
