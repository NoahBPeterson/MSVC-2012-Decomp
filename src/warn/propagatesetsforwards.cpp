// build: ltcg
// Propagates the definition sets forward over the blocks until nothing changes, minding loop headers.
#include "bitvector.h"

enum tagMEMPOOL { BitPool = 9 };
struct tagBLOCK;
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
struct tagEDGE {
    int field_0;
    tagEDGE *next;
    tagBLOCK *pred;
    tagBLOCK *succ;
    unsigned char flags;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagEDGE *preds;
    char field_c[0x20];
    tagBV *gen;
    char field_30[8];
    tagBV *in;
    tagBV *out;
    char field_40[8];
    tagBV *mask;
    char field_4c[0x64];
    tagNATURALLOOP *loop;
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
        b->in = in;
        tagBV *gen = b->gen;
        int pool = gen->pool;
        tagBV *out = BvAllocPbv((tagMEMPOOL)pool);
        out->pool = (char)pool;
        SbvCopy(out, gen);
        b->out = out;
    }
    tagBV *set = BvAllocPbv(BitPool);
    set->pool = 9;
    int changed;
    do {
        changed = 0;
        for (b = blocks->next; b; b = b->next) {
            SbvFreeList(set);
            for (tagEDGE *e = b->preds; e; e = e->next)
                if ((e->flags & 1)
                    && !(b->loop && b->loop->headers->block == b && e->pred->loop && e->pred->loop == b->loop)) {
                    tagNATURALLOOP *from = e->pred->loop;
                    if (from && !LpIsParentLoop(e->succ->loop, from))
                        SbvOr(set, from->preheader->out);
                    SbvOr(set, e->pred->out);
                }
            SbvAnd(set, b->mask);
            if (!SbvCmp(set, b->in)) {
                SbvCopy(b->in, set);
                SetUnion(b->out, set, b->gen);
                changed = 1;
            }
        }
    } while (changed);
    SbvFree(set);
}
