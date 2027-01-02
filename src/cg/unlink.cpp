// build: ltcg /Ob1
#include "cg.h"
#include "pool_items.h"
#include "context.h"

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

void CgRemoveOneCallee(tagCALLGRAPHEDGE *);
template<class T> void MscListUnlink(T *, T **);

// @ 0x100ee630 exact
tagCALLGRAPHNODE *CgAllocNode()
{
    return MscListNew(30, &tlsContext.freeCallNodes);
}

// The build.cpp and order.cpp helpers preserve ecx for the following unlink.
void CgRemoveCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node)
{
    tagCALLGRAPHEDGE **link = &node->callers;
    while (*link) {
        if (*link == edge) {
            *link = edge->nextCaller;
            return;
        }
        link = &(*link)->nextCaller;
    }
}

void CgRemoveFromOrderList(tagCALLGRAPHNODE *node)
{
    if (node->orderLink) {
        *node->orderLink = node->orderNext;
        if (node->orderNext)
            node->orderNext->orderLink = node->orderLink;
    }
    node->orderNext = 0;
    node->orderLink = 0;
}

// @ 0x101b1cd0 forced 0,4,1/2,3
void CgRemoveCallees(tagCALLGRAPHNODE *node)
{
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; ) {
        tagCALLGRAPHEDGE *next = edge->nextCallee;
        CgRemoveCallerEdge(edge, (tagCALLGRAPHNODE *)edge->callee);
        CgRemoveOneCallee(edge);
        edge = next;
    }
    node->callees = 0;
}

// @ 0x101b1c90 exact
void CgRemoveNode(tagCALLGRAPHNODE *node)
{
    CgRemoveCallees(node);
    CgRemoveFromOrderList(node);
    MscListUnlink(node, &CGnodes.value);
    tagCALLGRAPHNODE **freeList = &tlsContext.freeCallNodes;
    node->next = *freeList;
    *freeList = node;
}
