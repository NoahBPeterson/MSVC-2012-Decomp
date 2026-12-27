// build: ltcg
#include "invasion.h"
#include "context.h"

struct tagSBV {
    unsigned long firstBit;
    unsigned long bits[2];
    tagSBV *next;
};
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct BitVectorState { tagSBV *first[47], *last[47]; };

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
unsigned char SbvOrWithChange(tagBV *, tagBV *);
void ECGGetEscapingTypesFromEntryPoints(tagBV *, tagBV *);
void ECGGetInvadingTypesFromEntryPoints(tagBV *, tagBV *);
void ECGInvasionRelationClosure(tagBV *, tagBV *);
void ECGGetEntryPointsFromEscapingTypes(tagBV *, tagBV *);
void ECGGetEscapingTypesFromEgressPoints(tagBV *, tagBV *);
void ECGGetVirtualMemberFunctions(tagBV *, tagBV *, int (*)(tagSYMBOL *, tagRICHTYPE *));
int EgressFilterFunction(tagSYMBOL *, tagRICHTYPE *);
namespace TypeSystem {
void GetCOMInterfaceTypes(tagBV *);
unsigned char AnnotateDetectedOpenTypes(tagBV *);
}
void freemem(tagMEMPOOL pool);

// As in bitvect/storage.cpp, so that the link sees that the call keeps ecx.
__declspec(noinline) void SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(BitVectorState *)tlsContext.firstFreeNode).first[pool])
            (*(BitVectorState *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(BitVectorState *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(BitVectorState *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

static __forceinline void Difference(tagBV *result, tagBV *left, tagBV *right)
{
    SbvCopy(result, left);
    SbvMinus(result, right);
}

// Grows the sets of invading and escaping types and of entry points until nothing is added.
// @ 0x1013a5f0 forced 0,1,3,5,7,9,10,2,8,4,6; frame align pad; order 0 30 < 31 < 29
void ECGInvasionEscapeAnalysisIterate()
{
    tagBV *invading = NewSet(GraphPool);
    tagBV *newInvading = NewSet(GraphPool);
    tagBV *escaping = NewSet(GraphPool);
    tagBV *newEscaping = NewSet(GraphPool);
    tagBV *entryPoints = NewSet(GraphPool);
    tagBV *egressPoints = NewSet(GraphPool);

    TypeSystem::GetCOMInterfaceTypes(g_103e7290.value);
    ECGGetEscapingTypesFromEntryPoints(g_103e72a0.value, g_103e7294.value);
    ECGGetInvadingTypesFromEntryPoints(g_103e72a0.value, g_103e7290.value);

    tagBV *newEntryPoints = NewSet(GraphPool);
    int changed;
    do {
        changed = 0;
        SbvFreeList(invading);
        ECGInvasionRelationClosure(g_103e7290.value, invading);

        SbvFreeList(entryPoints);
        ECGGetEntryPointsFromEscapingTypes(g_103e7294.value, entryPoints);
        Difference(newEntryPoints, entryPoints, g_103e72a0.value);
        if (SbvOrWithChange(g_103e72a0.value, entryPoints))
            changed = 1;

        SbvFreeList(escaping);
        ECGGetEscapingTypesFromEntryPoints(newEntryPoints, escaping);
        SbvFreeList(newInvading);
        ECGGetInvadingTypesFromEntryPoints(newEntryPoints, newInvading);
        SbvOr(invading, newInvading);
        if (SbvOrWithChange(g_103e7290.value, invading))
            changed = 1;

        SbvFreeList(egressPoints);
        ECGGetVirtualMemberFunctions(invading, egressPoints, EgressFilterFunction);
        if (SbvOrWithChange(g_103e729c.value, egressPoints))
            changed = 1;

        SbvFreeList(newEscaping);
        ECGGetEscapingTypesFromEgressPoints(egressPoints, newEscaping);
        SbvOr(escaping, newEscaping);
        if (SbvOrWithChange(g_103e7294.value, escaping))
            changed = 1;
    } while (changed);

    SbvFree(newEntryPoints);
    TypeSystem::AnnotateDetectedOpenTypes(g_103e7290.value);
    freemem(GraphPool);
}
