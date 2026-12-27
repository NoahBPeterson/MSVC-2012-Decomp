// build: /Oi
// Rebuild the candidate list for single-use copy propagation from the tuples of the first block.
#include "context.h"
enum tagMEMPOOL { Mempool_8 = 8 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x10];
    unsigned long number;
};
struct Tuple {
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad_d[0x17];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    Tuple *dst;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
};
#include "accessors.h"
CHECKED_READ(tls_de3c)
extern const unsigned __int64 BIT_masks[];
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
tagSBV *__fastcall SbvAlloc(tagBV *bv);

static __forceinline tagBV *NewBitVector(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

static __forceinline tagSBV *GetWord(tagBV *bv, unsigned long base)
{
    tagSBV **link = &bv->head;
    tagSBV *word;
    while ((word = *link) != 0) {
        if (word->firstBit >= base) {
            if (word->firstBit == base)
                return word;
            break;
        }
        link = &word->next;
    }
    word = SbvAlloc(bv);
    word->firstBit = base;
    word->next = *link;
    *link = word;
    return word;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetWord(bv, bit & ~63)->bits |= BIT_masks[bit & 63];
}

// @ 0x1009b790 forced 0,2,3,4,5,6,8,9,10,11,14,17,15,16,13,12,7,1; counts entry=160 fill; speed off; reg t327 ecx
void __fastcall GoptSingleUseCopyPropRebuildCandidateList(tagFUNC *func)
{
    if (Read_tls_de3c(&tlsContext))
        SbvFree(Read_tls_de3c(&tlsContext));
    tagBV *list = NewBitVector(Mempool_8);
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->opcode == 0x510 && t->dst->kind == 2)
            SetBit(list, t->dst->sym->home->number);
    }
    if (!list->head) {
        SbvFree(list);
        list = 0;
    }
    tlsContext.tls_de3c = list;
}
