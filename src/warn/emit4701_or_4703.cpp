// build: ltcg
// Warns about each variable that some path reads before anything is assigned to it.
#include "context.h"
struct tagGRAPH;
struct tagBLOCK;
struct tagBV {
    void *words;
    unsigned char pool;
};
struct tagSBVNEXTPOS {
    int field_0[3];
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3f];
    unsigned char field_3f;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *owner;
    char field_10[0x28];
    unsigned long number;
};
struct tagFUNC {
    int field_0[2];
    tagBLOCK **blocks;
};
enum tagMEMPOOL { POOL_WARN = 9 };
char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
struct tagGRAPHNODE { tagGRAPHNODE *next; int field_4[5]; int flags; };
struct tagGRAPH { tagGRAPHNODE *first; };
__declspec(noinline) void GrInitUnvisited2(tagGRAPH *graph)
{
    for (tagGRAPHNODE *n = graph->first; n; n = n->next)
        n->flags &= ~2;
}
int RecursivelyFindUseWithoutDef(tagFUNC *, tagBLOCK *, unsigned long);
// @ 0x101ebe70 exact
void Emit4701_or_4703(tagFUNC *func, tagBV *undefined, unsigned long count)
{
    unsigned long *numbers = (unsigned long *)getmem(8, count * 4 + 4);
    tagBV *variables = BvAllocPbv(POOL_WARN);
    variables->pool = 9;
    tagSBVNEXTPOS position;
    for (unsigned long n = SbvNextEx(undefined, &position); n != -1; n = SbvNextEx(0, &position)) {
        tagSYM *variable = tlsContext.syms[n]->owner;
        if (!(variable->symbol->field_3f & 0x20) || tlsContext.uninitChecks) {
            SbvSetBit(variables, variable->number);
            numbers[variable->number] = tlsContext.syms[n]->number;
        }
    }
    for (unsigned long n = SbvNextEx(variables, &position); n != -1; n = SbvNextEx(0, &position)) {
        GrInitUnvisited2((tagGRAPH *)func->blocks);
        RecursivelyFindUseWithoutDef(func, *func->blocks, numbers[n]);
    }
    SbvFree(variables);
}
