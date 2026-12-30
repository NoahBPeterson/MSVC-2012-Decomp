// SSR tree helpers in misc.obj.
#include "bitvector.h"
#include "fleet/tuple_s057.h"

struct tagSSRTREE {
    tagSSRTREE *next;
    union { tagBV *symbols; tagSSRTREE *child; };
};
enum tagMEMPOOL { Mempool_8 = 8 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);       // ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z
void __fastcall SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *bv); // ?SsrTreePopulateBvSyms@@YIXPAUtagSSRTREE@@PAUtagBV@@@Z
int __fastcall SbvIsSubset(tagBV *a, tagBV *b);      // ?SbvIsSubset@@YIHPAUtagBV@@0@Z
void __fastcall SbvFree(tagBV *bv);                  // ?SbvFree@@YIXPAUtagBV@@@Z
void SbvOr(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);

// The list head holds the local set; subsequent links point to subtrees.
// @ 0x10050e90 forced 0,5,1,2,3,4~; frame align on
void SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *bv)
{
    if (tree) {
        if (tree->symbols)
            SbvOr(bv, tree->symbols);
        while (tree = tree->next)
            SsrTreePopulateBvSyms(tree->child, bv);
    }
}

// @ 0x101814d0 forced 0,1,3,2; frame align pad
unsigned long SsrTreeCardinality(tagSSRTREE *tree)
{
    if (!tree)
        return 0;
    tagBV *symbols = BvAllocPbv(Mempool_8);
    symbols->pool = 8;
    SsrTreePopulateBvSyms(tree, symbols);
    unsigned long count = SbvCount(symbols);
    SbvFree(symbols);
    return count;
}

// @ 0x101d6cd0 exact
int __fastcall SsrTreeFindTreeInTree(tagSSRTREE *a, tagSSRTREE *b)
{
    tagBV *x = BvAllocPbv(Mempool_8);
    x->pool = 8;
    tagBV *y = BvAllocPbv(Mempool_8);
    y->pool = 8;
    SsrTreePopulateBvSyms(a, x);
    SsrTreePopulateBvSyms(b, y);
    int result = SbvIsSubset(x, y);
    SbvFree(x);
    SbvFree(y);
    return result;
}
