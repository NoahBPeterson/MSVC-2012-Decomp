#include "bitvector.h"

struct tagSSRTREE {
    tagSSRTREE *next;
    union { tagBV *symbols; tagSSRTREE *child; };
};
enum tagMEMPOOL { TreePool = 5 };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long SbvCount(tagBV *);
unsigned long SbvChunkCount(tagBV *);
void SbvCopy(tagBV *, tagBV *);

// A single child with no local symbols can replace the whole tree.
// @ 0x10050da0 forced 0,1,15,2,3,14,4,6,7,13,5,8,12,9,11,10
tagSSRTREE *SsrTreeCompressTree(tagSSRTREE *tree, tagBV *all, tagMEMPOOL)
{
    if (!tree)
        return 0;
    tagSSRTREE *link = tree->next;
    if (!link)
        return tree;
    tagBV *symbols = tree->symbols;
    if ((!symbols || !SbvCount(symbols)) && !link->next)
        return link->child;
    if (SbvChunkCount(all) <= 2) {
        if (!symbols) {
            symbols = BvAllocPbv(TreePool);
            symbols->pool = TreePool;
            tree->symbols = symbols;
        }
        SbvCopy(tree->symbols, all);
        tree->next = 0;
    }
    return tree;
}

// @ 0x10042540 forced 0,1,3,4,5,6,7,8,9,10,12,13,14,15,16,18,17,11,2
int PosOfHighBit(unsigned __int64 value)
{
    int pos = 0;
    if (value > 0xffffffffui64) {
        value >>= 32;
        pos += 32;
    }
    if (value > 0xffff) {
        value >>= 16;
        pos += 16;
    }
    if (value > 0xff) {
        value >>= 8;
        pos += 8;
    }
    if (value > 15) {
        value >>= 4;
        pos += 4;
    }
    if (value > 3) {
        value >>= 2;
        pos += 2;
    }
    if (value > 1)
        ++pos;
    return pos;
}
