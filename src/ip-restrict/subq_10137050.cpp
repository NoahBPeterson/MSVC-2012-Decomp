// build: ltcg /D_HAS_EXCEPTIONS=0
// Library tree members from ip-restrict.obj.
#include "pool.h"
#include <map>
#include <utility>

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

typedef std::pair<const unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolEntry;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolEntry> > SymbolTree;

// @ 0x10137050 open 98% layout: the throw block is the cold piece at 102bf086, which the link shares with 0x100cef40; data/functions.csv lists it for that function only, so the check sees a conditional jump out of this one (as in 0x100fd0f0 and 0x10174850)
template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
