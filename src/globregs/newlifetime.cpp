// Starting a lifetime for a symbol in the global-register pass.
#include "bitvector.h"

enum tagMEMPOOL { MEMPOOL_8 = 8 };

// A lifetime record: the next record at +0, the set of the symbol's numbers at +4.
struct Lifetime {
    Lifetime *next;                             // 0x0
    tagBV *set;                                 // 0x4
};

// The lifetime list of the function being allocated (the record at +0x38 of the context).
struct LifetimeList {
    char pad_0[0xc];
    Lifetime *head;                             // 0xc
    char pad_10[4];
    int last_symbol;                            // 0x14
};
struct tagSYM {
    char pad_0[0x38];
    LifetimeList *list;                         // 0x38
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x101aa7e0 exact
int __fastcall NewLifetime(tagSYM *ctx, int number)
{
    Lifetime *lt = (Lifetime *)getmem(8, 8);
    tagBV *set = BvAllocPbv((tagMEMPOOL)9);
    set->pool = 9;
    lt->set = set;
    SbvSetBit(set, number);
    lt->next = ctx->list->head;
    ctx->list->head = lt;
    ctx->list->last_symbol = number;
    return number + 1;
}
