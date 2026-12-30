#include "bitvector.h"

struct tagSYMBOL {
    char field_0[0x28];
    unsigned long number;
};
struct tagSSRTREE {
    tagSSRTREE *next;
    union { tagBV *symbols; tagSSRTREE *child; };
};
enum tagMEMPOOL { TreePool = 5 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
char *getmem(unsigned, unsigned);
int SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);
int SsrTreeFindTreeInTree(tagSSRTREE *, tagSSRTREE *);
int SsrTreeFindAddTreeInTreeBv(tagBV *, tagSSRTREE *);
void SsrTreePopulateBvSyms(tagSSRTREE *, tagBV *);

// Both linked routines specialize the pool argument to 5.
// @ 0x101a4070 forced 0,2,7,1,3,4,5,6
tagSSRTREE *SsrTreeAddSymToTree(tagSSRTREE *tree, tagBV *all, tagSYMBOL *sym, tagMEMPOOL)
{
    if (!tree)
        tree = (tagSSRTREE *)getmem(TreePool, sizeof(tagSSRTREE));
    else if (SsrTreeFindSymInTree(tree, sym))
        return tree;
    if (!tree->symbols) {
        tagBV *symbols = BvAllocPbv(TreePool);
        symbols->pool = TreePool;
        tree->symbols = symbols;
    }
    SbvSetBit(tree->symbols, sym->number);
    if (all)
        SbvSetBit(all, sym->number);
    return tree;
}

// @ 0x101a99c0 forced 0,1,4,5,7,9,2,3,8,6; frame align pad
tagSSRTREE *SsrTreeAddTreeToTree(tagSSRTREE *tree, tagBV *all, tagSSRTREE *child, tagMEMPOOL)
{
    if (!child)
        return tree;
    if (!tree) {
        tree = (tagSSRTREE *)getmem(TreePool, sizeof(tagSSRTREE));
        if (all)
            SsrTreePopulateBvSyms(child, all);
    } else if (all ? SsrTreeFindAddTreeInTreeBv(all, child) : SsrTreeFindTreeInTree(tree, child)) {
        return tree;
    }
    tagSSRTREE *link = (tagSSRTREE *)getmem(TreePool, sizeof(tagSSRTREE));
    link->next = tree->next;
    tree->next = link;
    link->child = child;
    return tree;
}
