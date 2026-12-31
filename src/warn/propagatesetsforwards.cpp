// build: ltcg
// Propagates the definition sets forward over the blocks until nothing changes, minding loop headers.
#include "block.h"
#include "bitvector.h"

enum tagMEMPOOL { BitPool = 9 };
struct tagBLOCKLIST {
    tagBLOCK *block;
};
struct tagNATURALLOOP {
    tagNATURALLOOP *parent;
    char field_4[8];
    tagBLOCKLIST *headers;
    int field_10;
    tagBLOCK *preheader;
};
struct tagARC {
    int field_0;
    tagARC *next;
    tagBLOCK *pred;
    tagBLOCK *succ;
    unsigned char flags;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
// The real callee (101882d0, src/loop/parent.cpp), so that the caller knows which registers it leaves alone.
__declspec(noinline) int LpIsParentLoop(tagNATURALLOOP *loop, tagNATURALLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}
// Makes out the union of two sets.
static __forceinline void SetUnion(tagBV *out, tagBV *a, tagBV *b)
{
    SbvCopy(out, a);
    SbvOr(out, b);
}
// @ 0x10188160 forced 0,1,2,3,4,5,16,6,7,11,14,15,17,19,20,21,22,18,8,9,10,12,13
void PropagateSetsForwards(tagBLOCK *blocks, int)
{
    tagBLOCK *b;
    for (b = blocks; b; b = b->next) {
        tagBV *in = BvAllocPbv(BitPool);
        in->pool = 9;
        b->in_38 = in;
        tagBV *gen = b->gen;
        int pool = gen->pool;
        tagBV *out = BvAllocPbv((tagMEMPOOL)pool);
        out->pool = (char)pool;
        SbvCopy(out, gen);
        b->out_3c = out;
    }
    tagBV *set = BvAllocPbv(BitPool);
    set->pool = 9;
    int changed;
    do {
        changed = 0;
        for (b = blocks->next; b; b = b->next) {
            SbvFreeList(set);
            for (tagARC *e = b->preds; e; e = e->next)
                if ((e->flags & 1)
                    && !(b->loop_b0 && b->loop_b0->headers->block == b && e->pred->loop_b0 && e->pred->loop_b0 == b->loop_b0)) {
                    tagNATURALLOOP *from = e->pred->loop_b0;
                    if (from && !LpIsParentLoop(e->succ->loop_b0, from))
                        SbvOr(set, from->preheader->out_3c);
                    SbvOr(set, e->pred->out_3c);
                }
            SbvAnd(set, b->mask);
            if (!SbvCmp(set, b->in_38)) {
                SbvCopy(b->in_38, set);
                SetUnion(b->out_3c, set, b->gen);
                changed = 1;
            }
        }
    } while (changed);
    SbvFree(set);
}
