#include "accesscontrolled.h"
struct tagCGNLIST {
    char field_0[0xc];
};
struct tagCGNSCC {
    tagCGNLIST nodes;
    tagCGNSCC *next;
};
extern AccessControlled<tagCGNSCC *, ValidateNoWorkerWrite> CGNodeSccs;
char *getmem(unsigned pool, unsigned size);
void CgNodeStackInit(tagCGNLIST *stack, unsigned long size);

// A new strongly connected component of the call graph, with room for 8 nodes.
// @ 0x1013b060 exact
tagCGNSCC *CgAddNewCgnScc()
{
    tagCGNSCC *scc = (tagCGNSCC *)getmem(8, sizeof(tagCGNSCC));
    CgNodeStackInit(&scc->nodes, 8);
    scc->next = CGNodeSccs.value;
    CGNodeSccs.value = scc;
    return scc;
}
