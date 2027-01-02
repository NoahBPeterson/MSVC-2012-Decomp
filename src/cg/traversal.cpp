// build: ltcg /Ob1
#include "cg.h"
#include "module.h"
#include <intrin.h>
#include <string.h>

struct tagCGNLIST {
    tagCALLGRAPHNODE **nodes;
    long top;
    unsigned long capacity;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
char *getmem(unsigned, unsigned);

// @ 0x1013aff0 forced counts entry=1000 fill L2=999/1; frame align pad; speed off
void CgNodeStackPush(tagCGNLIST *stack, tagCALLGRAPHNODE *node)
{
    if (++stack->top == stack->capacity) {
        stack->capacity *= 2;
        tagCALLGRAPHNODE **nodes = (tagCALLGRAPHNODE **)getmem(8, stack->capacity * sizeof(*nodes));
        memcpy(nodes, stack->nodes, stack->top * sizeof(*nodes));
        stack->nodes = nodes;
    }
    stack->nodes[stack->top] = node;
}

// @ 0x1013b0c0 forced 0,1,10,2,4,6,7,8,9,3,5; speed off
tagCALLGRAPHNODE *CgSelectPopularNode(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b)
{
    unsigned short aCount = a->popularity;
    unsigned short bCount = b->popularity;
    if (bCount < aCount)
        return a;
    if (bCount > aCount)
        return b;
    tagSYMBOL *left = a->symbol;
    tagSYMBOL *right = b->symbol;
    unsigned short leftOrder = left->module->order;
    unsigned short rightOrder = right->module->order;
    if (rightOrder > leftOrder)
        return a;
    if (rightOrder < leftOrder)
        return b;
    if ((int)left->assignedID < (int)right->assignedID)
        return a;
    return b;
}

// Keep the accessor visible so LTCG can preserve the node across the call.
int SSMarkIsInstantiate(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->instantiationFlags, 5);
}

// @ 0x101acda0 forced 0,1,2,9,10,11,3,8,4,5,7,6
void CgPropagateInstantiate()
{
    int changed;
    do {
        changed = 0;
        for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
            if (!(node->symbol->instantiationFlags & 0x20))
                continue;
            for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->nextCallee) {
                tagSYMBOL *sym = ((tagCALLGRAPHNODE *)edge->callee)->symbol;
                if (!(sym->attributes & 0x400) && !(sym->instantiationFlags & 0x20)) {
                    SSMarkIsInstantiate(sym);
                    changed = 1;
                }
            }
        }
    } while (changed);
}
