#include "tuple.h"
enum tagMEMPOOL { RegPool = 5 };
extern const unsigned __int64 BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV { tagSBV *head; unsigned char pool; };
struct tagSYM {
    char field_0[12];
    tagSYM *equiv;
    char field_10[16];
    unsigned long number;
};
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct Graph { tagBLOCK *entry; };
struct tagFUNC { tagSYM *sym; int field_4; Graph *graph; };
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvOr(tagBV *, tagBV *);

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *p = *link;
    for (;;) {
        if (!p || p->firstBit > base) {
            p = SbvAlloc(bv);
            p->firstBit = base;
            p->next = *link;
            *link = p;
            break;
        }
        if (p->firstBit == base)
            break;
        link = &p->next;
        p = *link;
    }
    p->bits |= BIT_masks[bit & 63];
}

// @ 0x1016d5f0 open 94% layout: after padding, reg src ecx and block ordering, the sparse set search branches above to insert rather than below to advance.
tagBV *MscCollectUsedRegs(tagFUNC *func, int *)
{
    tagBV *used = BvAllocPbv(RegPool);
    used->pool = RegPool;
    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe) {
            Tuple *src = t->src;
            if (src->kind == 4 && src->sym == func->sym)
                continue;
        }
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            switch (dst->kind) {
            case KIND_REG:
                SetBit(used, dst->reg->equiv->number);
                break;
            case 10:
                SbvOr(used, (tagBV *)dst->sym);
                break;
            }
        }
    }
    return used;
}
