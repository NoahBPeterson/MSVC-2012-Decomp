// build: ltcg
// Finds the parameter sets that the remainder of a partially inlined function needs.
#include "tuple.h"
struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    int field_24, field_28;
    tagBV *field_2c, *field_30, *field_34;
    int field_38, field_3c;
    tagBV *field_40, *field_44;
    char field_48[0x70];
    int number;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
enum tagMEMPOOL { POOL_9 = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(POOL_9);
    set->pool = 9;
    return set;
}
struct tagBLOCKLIST;
void SbvFreeList(tagBV *);
void PtInlParamsGenKill(tagFUNC *, tagBV *);
__declspec(noinline) void PtInlIterateParamSets(tagFUNC *func)
{
    func->field_4 = 0;
}
void PtInlGetMinParamSets(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
// @ 0x1017f090 forced 0,8,1,5,6,7,2,3,9/4; frame align pad
void PtInlFindRemainderParams(tagFUNC *func, tagBLOCKLIST *list, tagBV *in, tagBV *out)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (block->flags & 1) {
            block->field_2c = NewSet();
            if (block->field_44)
                SbvFreeList(block->field_44);
            else
                block->field_44 = NewSet();
        }
        if (block->flags & 2) {
            block->field_30 = NewSet();
            block->field_40 = NewSet();
            block->field_34 = NewSet();
        }
    }
    tagBV *gen = NewSet();
    PtInlParamsGenKill(func, gen);
    PtInlIterateParamSets(func);
    PtInlGetMinParamSets(func, list, gen, in, out);
    SbvOr(in, out);
    SbvFree(gen);
}
