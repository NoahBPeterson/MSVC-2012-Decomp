// Tree node allocation from ip-restrict.obj (std::_Tree_buy members).
#include <map>
#include "pool.h"

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}

// @ 0x10137200 forced frame align pad
template class std::_Tree_buy<std::pair<const unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *>,
                              UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;
