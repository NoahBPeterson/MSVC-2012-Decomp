#include "callgraphnode.h"
#include "fesymbol.h"
#include "block.h"
class Tuple;
int InlInvariantArgs(Tuple *call);

// Notes that a call inside a loop passes only arguments the loop does not change.
// @ 0x10107a40 forced 0,1,2,3,8,4,5,6,7
void PtInlProcessCallSiteInvariantArgs(tagBLOCK *block, Tuple *call, tagSYMBOL *callee)
{
    if (callee && (callee->flags_3b & 0x8000)) {
        tagCALLGRAPHNODE *node = callee->node;
        if (node && (node->flags & 0x100) && !node->hasInvariantArgs && block->loopDepth && InlInvariantArgs(call))
            node->hasInvariantArgs = 1;
    }
}
