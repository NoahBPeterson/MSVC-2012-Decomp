// build: /Ob1
#include "cg.h"

struct tagCGNLIST {
    tagCALLGRAPHNODE **nodes;
    long top;
    unsigned long capacity;
};

struct tagCGNSCC {
    tagCGNLIST members;
    tagCGNSCC *next;
};

extern AccessControlled<tagCGNSCC *, ValidateNoWorkerWrite> CGNodeSccs;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e5f54;
char *getmem(unsigned pool, unsigned size);
void CgIdentifyStronglyConnectedComponents();
void CgIdentifyRecursionInSccNode(tagCALLGRAPHNODE *, tagCGNLIST *);
tagCALLGRAPHNODE *CgSelectPopularNode(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);

// @ 0x1013ace0 exact
void CgNodeStackInit(tagCGNLIST *stack, unsigned long capacity)
{
    stack->capacity = capacity;
    stack->nodes = (tagCALLGRAPHNODE **)getmem(8, capacity * sizeof(*stack->nodes));
    stack->top = -1;
}

// @ 0x1013b040 forced 0,2,3,1
tagCALLGRAPHNODE **CgNodeStackTop(tagCGNLIST *stack)
{
    return stack->top == -1 ? 0 : &stack->nodes[stack->top];
}

// @ 0x1013b090 forced 0,1,2,3,5,6,7,4; reg entry ecx
tagCALLGRAPHNODE *CgSelectPopularEntryInScc(tagCGNSCC *component)
{
    tagCALLGRAPHNODE *entry = 0;
    long top = component->members.top;
    if (top >= 0) {
        tagCALLGRAPHNODE **node = component->members.nodes;
        long remaining = top + 1;
        do {
            if (entry)
                entry = CgSelectPopularNode(entry, *node);
            else
                entry = *node;
            ++node;
        } while (--remaining);
    }
    return entry;
}

// @ 0x1013acb0 exact
void CgIdentifyRecursionInScc(tagCGNSCC *component)
{
    tagCALLGRAPHNODE *entry = CgSelectPopularEntryInScc(component);
    tagCGNLIST stack;
    CgNodeStackInit(&stack, 16);
    CgIdentifyRecursionInSccNode(entry, &stack);
}

// @ 0x1013ac80 exact
void CgIdentifyRecursion()
{
    CgIdentifyStronglyConnectedComponents();
    g_103e5f54.value = 0;
    for (tagCGNSCC *component = CGNodeSccs.value; component; component = component->next)
        CgIdentifyRecursionInScc(component);
}
