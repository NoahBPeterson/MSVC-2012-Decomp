// The definitions of a symbol that reach a point. The sparse lists use the same
// pool layout as bitvect/storage.h. Local helpers mirror the inlined operations.
// ComputeReachingDefs is in computereachingdefs.cpp.
#include "internal.h"
#include "context.h"

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    int pool : 8;
    unsigned bitCount : 24;
};
struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern const unsigned __int64 BIT_masks[];

char *__fastcall getmem(unsigned, unsigned);
void __fastcall SbvFreeNode(tagBV *, tagSBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);

static __forceinline tagBV *NewSet(int pool)
{
    tagBV *bv = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
    if (bv) {
        (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    bv->pool = pool;
    return bv;
}

static __forceinline tagSBV *TakeNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline void EmptySet(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline void CopySet(tagBV *dst, tagBV *src)
{
    tagSBV *available = dst->head;
    tagSBV *out = available;
    for (tagSBV *node = src->head; node; node = node->next) {
        if (!available) {
            tagSBV *fresh = TakeNode(dst);
            if (out) {
                fresh->next = out->next;
                out->next = fresh;
            } else {
                fresh->next = dst->head;
                dst->head = fresh;
            }
            out = fresh;
        } else {
            out = available;
            available = available->next;
        }
        out->firstBit = node->firstBit;
        out->bits = node->bits;
    }
    while (available) {
        tagSBV *next = available->next;
        SbvFreeNode(dst, available);
        available = next;
    }
}

static __forceinline tagBV *CloneSet(tagBV *src)
{
    tagBV *copy = NewSet(src->pool);
    CopySet(copy, src);
    return copy;
}

struct SymbolDefSets {
    tagBV *definitions;
};

static __forceinline tagBV *SymbolDefinitions(tagSYM *sym)
{
    return ((SymbolDefSets *)sym->field_38)->definitions;
}

// @ 0x100d0950 forced 0,1,3,4,7,8,10,11,12,13,14,20,22,23,25,26,27,30,31,32,34,37,35,39,38,40,41,42,43,44,21,36,5,6~,9,33,15,16,17,18,19,2/24,28,29
tagBV *__fastcall SymReachingDefs(tagSYM *sym, tagBV *reaching)
{
    tagBV *result = NewSet(9);
    for (tagSYM *p = sym->field_c; p; p = (tagSYM *)p->field_10) {
        if (sym == p || (sym->field_28 < p->field_28 + p->field_24 &&
                         p->field_28 < sym->field_28 + sym->field_24)) {
            tagBV *defs = CloneSet(SymbolDefinitions(p));
            SbvAnd(defs, reaching);
            SbvOr(result, defs);
            EmptySet(defs);
            int pool = defs->pool;
            defs->nextFree = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
            (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = defs;
        }
    }
    return result;
}
