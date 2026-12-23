// Library tree members from ip-restrict.obj.
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

// @ 0x10136f20 exact
template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
