#include "callgraph.h"
#include "fesymbol.h"
#include "accesscontrolled.h"
struct tagBV;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void FbvZeroAll(tagBV *bv);
void FbvSetBit(tagBV *bv, unsigned long bit);
class CallGraph {
    char field_0[8];
    tagBV *entryPoints;
public:
    bool IsValidNode(tagCALLGRAPHNODE *node) const;
private:
    void IdentifyEntryPoints();
};

// Marks the functions that something outside the module can call.
// @ 0x10137fa0 forced 0,5,1,2,4,3,6
void CallGraph::IdentifyEntryPoints()
{
    FbvZeroAll(entryPoints);
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next)
        if (IsValidNode(n) && (n->symbol->flags_20 & 0x2040))
            FbvSetBit(entryPoints, n->index);
}
