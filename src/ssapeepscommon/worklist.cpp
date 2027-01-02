// build: ltcg /Ob1
#include "ssa.h"
#include "symbol.h"
#include "context.h"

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
extern const unsigned long RegAttrib[];

namespace PpSsaFoldMemOpEqNS {

bool IsLoad(Tuple *);

// @ 0x10185b40 exact
bool IsMemory(Tuple *operand)
{
    unsigned char kind = operand->kind;
    return kind == 6 || kind == 2;
}

// @ 0x10185960 forced 0,1,3,4,2
bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand);

// The helper is marked in matchpatternhelper.cpp; it is repeated here because the forced build of
// MatchPattern1 below only comes out with its callee in the same file.
bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand)
{
    unsigned char kind = operand->kind;
    // Eligible operand kinds: 1, 2, 5 and 6.
    if (!((1u << (kind & 31)) & 0x66))
        return false;
    if (kind == 1 && operand->reg && operand->reg->kind == 1 &&
        (RegAttrib[operand->reg->number] & 4))
        return false;
    Tuple *def = operand->udLink;
    if (!def)
        return false;
    Tuple *candidate = def->udLink;
    load = candidate;
    if (!IsLoad(candidate) || Tuple::CmpLeafs(candidate->src, store->dst))
        return false;
    if (tlsContext.uses[def->ssaBits >> 2].count != 1)
        return false;
    return !Tuple::QuerySideEffectHelper(load, 1);
}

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
