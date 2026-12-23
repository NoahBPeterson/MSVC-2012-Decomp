// build: ltcg /Ob1
#include "ssa.h"

struct tagPPSSAWORKLIST {
    Tuple *items[100];
    int visited;
    int count;
};

// @ 0x1007d470 exact
int PpSsaWLItemIsInList(tagPPSSAWORKLIST *list, Tuple *item)
{
    for (int i = 0; i < list->count; ++i)
        if (list->items[i] == item)
            return 1;
    return 0;
}

// A duplicate succeeds even when the work list is full.
// @ 0x1007d440 forced 0,4,5,1,3,2
int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *list, Tuple *item)
{
    if (!PpSsaWLItemIsInList(list, item)) {
        if (list->count == 100)
            return 0;
        list->items[list->count] = item;
        ++list->count;
    }
    return 1;
}

// @ 0x101a6030 exact
int PpSsaWLAllVisited(tagPPSSAWORKLIST *list)
{
    return list->visited == list->count;
}

struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

namespace PpSsaFoldMemOpEqNS {

bool IsLoad(Tuple *);

bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand);
// @ 0x10185b40 exact
bool IsMemory(Tuple *operand)
{
    unsigned char kind = operand->kind;
    return kind == 6 || kind == 2;
}

// @ 0x10185960 forced 0,1,3,4,2
bool MatchPattern1(Tuple *op, Tuple *store, Tuple *&result)
{
    Tuple *first = op->src;
    if (first->next && IsMemory(first->next))
        return false;
    return MatchPatternHelper(op, store, result, first);
}

// @ 0x101859d0 forced 0,1,3,4,2; reg t131 edx
bool MatchPattern3(Tuple *op, Tuple *store)
{
    Tuple *second = op->src->next;
    if (!second || !IsMemory(second))
        return false;
    if (Tuple::CmpLeafs(store->dst, second))
        return false;
    return true;
}

}
