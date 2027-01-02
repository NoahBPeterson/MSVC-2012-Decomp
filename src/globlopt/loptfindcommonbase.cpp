// Finds the nearest variable that both induction variables are built on.
#include "tuple.h"
#include "bitvector.h"
#include "symbol.h"

struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagIV {
    int field_0[3];
    Tuple *base;                    // 0x0c
};
struct tagGOPTLIST;
enum tagMEMPOOL { MEMPOOL_0 };
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *set, unsigned long index);
void SbvAnd(tagBV *set, tagBV *other);
unsigned char SbvTestBit(tagBV *set, unsigned long index);
void SbvFree(tagBV *set);

// @ 0x10158230 forced 0,1,2,3,5,6,7,11,8,9,12,13,14,15,17,18,4,10,16; prio _basesOfA$1 last
Tuple *LoptFindCommonBase(Tuple *a, Tuple *b)
{
    tagBV *basesOfA = BvAllocPbv((tagMEMPOOL)9);
    basesOfA->pool = 9;
    for (tagSYM *sym = a->sym; sym; sym = sym->field_1c_p ? ((tagIV *)sym->field_1c_p)->base->sym : 0)
        SbvSetBit(basesOfA, sym->number);
    tagBV *basesOfB = BvAllocPbv((tagMEMPOOL)9);
    basesOfB->pool = 9;
    for (tagSYM *sym = b->sym; sym; sym = sym->field_1c_p ? ((tagIV *)sym->field_1c_p)->base->sym : 0)
        SbvSetBit(basesOfB, sym->number);
    SbvAnd(basesOfA, basesOfB);
    do {
        tagSYM *sym = a->sym;
        if (SbvTestBit(basesOfA, sym->number))
            break;
        a = sym->field_1c_p ? ((tagIV *)sym->field_1c_p)->base : 0;
    } while (a);
    SbvFree(basesOfA);
    SbvFree(basesOfB);
    return a;
}
