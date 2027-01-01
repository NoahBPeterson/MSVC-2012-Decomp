// ecg.obj: the last steps on the extended call graph.
#include "callgraph.h"


template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;     // CGnodes: all nodes of the call graph

void ECGAddCallGraphEdges(tagCALLGRAPHNODE *node);
void CgIdentifyRecursion();

// Adds the call edges still owed by the nodes that have some, clears what says so, and finds the recursion.
// @ 0x1013ab50 forced 0,5,1,4,2,3,6
void ECGFinalizeExtendedCallGraph()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (node->flags_b3 & 2 && node->countF4 != node->countF6)
            ECGAddCallGraphEdges(node);
        node->flags_fc &= ~0xc;
    }
    CgIdentifyRecursion();
}
