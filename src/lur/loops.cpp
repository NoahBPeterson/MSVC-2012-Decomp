#include "lur.h"

// @ 0x101d2070 exact
int __fastcall LurContainedInNests(tagLOOP *inner, tagLOOP *outer)
{
    if (!inner)
        return 0;
    if (inner == outer)
        return 1;
    if (LurContainedInNests(inner->nested, outer))
        return 1;
    return LurContainedInNests(inner->next, outer);
}

// @ 0x101d2e50 exact
int __fastcall LurIsExitBlock(tagLOOP *loop, tagBLOCK *block)
{
    tagBLOCKLIST *e = loop->exits;
    while (e) {
        if (e->block == block)
            return 1;
        e = e->next;
    }
    return 0;
}
