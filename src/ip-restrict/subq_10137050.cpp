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

// @ 0x10137050 open 98% layout: byte-exact with `layout 0,2,3,9,21,22,4,5,6,7,8,10,11,12,14,15,16,20,17,19,13,18/1` forced once data/functions.csv lists the cold piece 102bf086:12 for this function too (tried with such a table). The link folded that piece with the one of 0x100cef40, and the table gives it to that function only, so the check sees a jump out of this one
template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
