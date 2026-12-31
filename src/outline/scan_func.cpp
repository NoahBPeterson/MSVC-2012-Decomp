#include "block.h"
class Tuple;
struct FlowGraph {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
    char field_c[0xdc];
    unsigned flags;
};
int OtlScanTuplist(tagFUNC *, tagFUNC *, Tuple *, unsigned long, int);
int OtlScanFuncLeaves(tagFUNC *, Tuple *);
int MscCheckNoReturnBlock(tagBLOCK *);

// @ 0x101df3f0 forced frame align on
int OtlScanFuncForAttribs(tagFUNC *func, tagFUNC *other, unsigned long mask, int scanLeaves)
{
    int result = OtlScanTuplist(func, other, func->graph->first->first, mask, 0);
    if (scanLeaves)
        result |= OtlScanFuncLeaves(func, func->graph->first->first);
    if (other && MscCheckNoReturnBlock(func->graph->last))
        other->flags |= 1;
    return result;
}
