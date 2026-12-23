// build: ltcg
// Library vector members from ip-restrict.obj.
#include "pool.h"
#include <vector>

namespace InterProceduralRestrictAnalysis {
class RestrictToRestrictDependencyEdge;
}

// @ 0x101373c0 forced inline ?_Xlen@?$vector@PAVRestrictToRestrictDependencyEdge@InterProceduralRestrictAnalysis@@V?$UTCPoolAllocator@$0CN@PAVRestrictToRestrictDependencyEdge@InterProceduralRestrictAnalysis@@@@@std@@IBEXXZ no; frame align pad
typedef std::vector<InterProceduralRestrictAnalysis::RestrictToRestrictDependencyEdge *,
    UTCPoolAllocator<45, InterProceduralRestrictAnalysis::RestrictToRestrictDependencyEdge *> > Edges;
template void Edges::push_back(InterProceduralRestrictAnalysis::RestrictToRestrictDependencyEdge *const &);
template void Edges::_Reserve(unsigned int);
