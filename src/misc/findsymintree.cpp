#include "fesymbol.h"
struct tagBV;
struct tagSSRTREE {
    tagSSRTREE *next;
    union {
        tagBV *symbols;
        tagSSRTREE *child;
    };
};
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// 1 when a symbol is in the set at the root of a tree or in one of its subtrees.
// @ 0x101a40e0 forced 0,1,2,3,7,5,6,4
int SsrTreeFindSymInTree(tagSSRTREE *tree, tagSYMBOL *sym)
{
    if (!tree)
        return 0;
    if (tree->symbols && SbvTestBit(tree->symbols, sym->number))
        return 1;
    for (tree = tree->next; tree; tree = tree->next)
        if (SsrTreeFindSymInTree(tree->child, sym))
            return 1;
    return 0;
}
