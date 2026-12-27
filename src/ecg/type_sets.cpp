#include "invasion.h"
#include "context.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *next; };
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
tagRICHTYPE *ECGInvasionAnalysisGetTypeClosure(tagRICHTYPE *, tagBV *, int);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x10136800 forced frame align pad
void ECGInitializeBeforeWpaPrePass()
{
    if (!TypeSystem::DoTypeOptimizations())
        return;
    g_103e728c.value = NewSet(AnalysisPool);
    g_103e7290.value = NewSet(AnalysisPool);
    g_103e7294.value = NewSet(AnalysisPool);
    g_103e729c.value = NewSet(AnalysisPool);
    g_103e72a4.value = NewSet(AnalysisPool);
    TypeSystem::ComputeTypeDerivedSizes();
}

// @ 0x10053610 forced frame align pad
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *type, tagBV *types, int flags)
{
    tagBV *set = NewSet(GraphPool);
    tagRICHTYPE *result = ECGInvasionAnalysisGetTypeClosure(type, set, flags);
    SbvOr(types, set);
    SbvFreeList(set);
    tagBV **freeList = &tlsContext.freeVectors[set->pool];
    set->next = *freeList;
    *freeList = set;
    return result;
}

// @ 0x100533d0 forced 0,1,2,8,4,7,5,6,3; speed on
int EgressFilterFunction(tagSYMBOL *symbol, tagRICHTYPE *)
{
    unsigned long bit = symbol->id;
    unsigned long first = bit & ~63UL;
    tagSBV *p = g_103e728c.value->head;
    while (p && p->firstBit < first)
        p = p->next;
    if (!p || p->firstBit != first)
        return 0;
    return (p->bits & BIT_masks[bit & 63]) != 0;
}
