// build: /O2
// Definition and use chains for the loop optimiser's tracked symbols.
#include "tuple.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *instr;
    char field_8[8];
};

struct tagSYM {
    char field_0[0x20];
    unsigned key;
    char field_24[0x38];
    tagGOPTLIST *defs, *uses;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *begin, *end;
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first, *last;
};

#pragma pack(push, 4)
struct Segment {
    unsigned long base;
    unsigned __int64 bits;
    Segment *next;
};
#pragma pack(pop)
struct tagBV { Segment *first; };
struct tagSBVNEXTPOS {
    Segment *segment;
    unsigned low, high;
};
struct LoopState {
    char field_0[0xdd8c];
    tagBV *tracked;
    char field_dd90[0xe0];
    tagGOPTLIST *freeList;
};
extern __declspec(thread) LoopState tls_0;
extern const unsigned __int64 BIT_masks[];
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
void GoptListAlloc();

static __forceinline unsigned KindIn(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int tracked(unsigned long key)
{
    unsigned long base = key & ~63;
    Segment *s = tls_0.tracked->first;
    while (s && s->base < base)
        s = s->next;
    if (!s || s->base != base)
        return 0;
    return (s->bits & BIT_masks[key & 63]) != 0;
}

// One helper for each list, so that their locals have different names (the forced lines tell them apart by name).
static __forceinline void addUse(tagGOPTLIST *&head, Tuple *instr)
{
    tagGOPTLIST *uses = head;
    if (!tls_0.freeList)
        GoptListAlloc();
    tagGOPTLIST *entry = tls_0.freeList;
    tls_0.freeList = entry->next;
    entry->instr = instr;
    entry->next = uses;
    head = entry;
}

static __forceinline void addDef(tagGOPTLIST *&head, Tuple *instr)
{
    tagGOPTLIST *defs = head;
    if (!tls_0.freeList)
        GoptListAlloc();
    tagGOPTLIST *entry = tls_0.freeList;
    tls_0.freeList = entry->next;
    entry->instr = instr;
    entry->next = defs;
    head = entry;
}

// @ 0x1010e380 forced 0,1,2,3,4,5,6,10,11,12,13,14,15,16,17,21,22,23,24,25,26,27,28,29,34,35,36,37,38,39,30,31,33,18,20,7,8,9~,19,32; shrinkwrap off; prio t583 last; prio _t$1 first; reg _t$1 edi; reg _loop$1 esi; reg t551 eax; reg t581 eax; reg t583#1 ecx; reg _s$1#1 edx; reg t558 edx; reg t571 ecx; reg t562 eax; prio _uses$1 last; prio _defs$1 last; reg t583#5 edx
void LoptCalcDefUse(tagLOOP *loop)
{
    if (!tls_0.tracked->first)
        return;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(tls_0.tracked, &pos); key != ~0ul; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        sym->uses = 0;
        sym->defs = 0;
    }
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        for (Tuple *t = block->begin->next; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            unsigned char kind = ((unsigned char *)&t->field_24)[1];
            if (kind >= 1)
                switch (kind) {
                case 1:
                case 2:
                case 0x12:
                    continue;
                }
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindIn(src, 6)) {
                    tagSYM *srcSym = src->sym;
                    if (tracked(srcSym->key))
                        addUse(srcSym->uses, t);
                }
            }
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (KindIn(dst, 6)) {
                    tagSYM *dstSym = dst->sym;
                    if (tracked(dstSym->key))
                        addDef(dstSym->defs, t);
                }
            }
        }
    }
}
