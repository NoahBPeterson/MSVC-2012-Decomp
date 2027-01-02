#include "callgraphnode.h"
#include "accesscontrolled.h"
struct tagCGNLIST {
    int fields[3];
};


extern AccessControlled<int, ValidateNoWorkerWrite> g_103e5f50;
struct tagCGNSCC;
extern AccessControlled<tagCGNSCC *, ValidateNoWorkerWrite> CGNodeSccs;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void CgNodeStackInit(tagCGNLIST *stack, unsigned long size);
void CgIdentifySccNode(tagCALLGRAPHNODE *node, tagCGNLIST *stack);

// Finds the groups of functions that call each other, from every node not visited yet.
// @ 0x1013ade0 forced 0,4,1,2,3,5
void CgIdentifyStronglyConnectedComponents()
{
    tagCGNLIST stack;
    g_103e5f50.value = 0;
    CGNodeSccs.value = 0;
    CgNodeStackInit(&stack, 16);
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next)
        if (!n->sccState)
            CgIdentifySccNode(n, &stack);
}
