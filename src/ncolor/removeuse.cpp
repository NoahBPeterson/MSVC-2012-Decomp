// build: ltcg
// Removing one use of a region: the region whose range covers the tup is looked up on the lifetime's list
// of regions, and the use is dropped from that region's list. The whole-program build is what lets the
// region stay in ecx over the call of NColTupInRegion, as in the original: the linker sees the callee's
// body in this file and that it leaves ecx alone. (Without /LTCG the build keeps the region in esi and
// pushes edi as well.)
#include "fleet/ncolor_s003.h"

struct tagNCOLTUPNUMLIST;

// A run of tups in one region, chained off tagNCOLREGION::field_10 (the shared header types that field int).
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    int field_4;
    unsigned start;                                 // 0x8: first tup of the range
    unsigned end;                                   // 0xc: last tup of the range, inclusive
};

// A region on a lifetime's list: its first field links the list.
struct LifeRegion {
    LifeRegion *next;                               // 0x0 (tagNCOLREGION::field_0)
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    NCOLUSE *uses;                                  // 0x18, sorted by position
};

struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    tagNCOLREGION *regions;                         // 0x8
    tagNCOLREGION *tree;
    char field_10[0x3c];
    unsigned flags;
};

// The range of region that tup lies in, and nothing when there is none: the ranges stand in order, so the
// walk stops at the first that starts above tup.
// @ 0x100c7b90 exact
tagNCOLTUPRGN *NColTupInRegion(tagNCOLREGION *preg, unsigned tup)
{
    tagNCOLTUPRGN *prgn = (tagNCOLTUPRGN *)preg->field_10;
    if (!prgn)
        return 0;
    do {
        if (tup < prgn->start)
            return 0;
        if (tup <= prgn->end)
            return prgn;
    } while ((prgn = prgn->next) != 0);
    return 0;
}

void NColRemoveFromTupList(tagNCOLTUPNUMLIST **list, unsigned position);

// Walk the lifetime's regions to the first whose range covers position, and remove the use from that
// region's list. (The walk also ends when the list does; the original then goes on with a null region.)
// @ 0x100c66e0 forced 0,3,1,4,2
void NColRemoveRegionUse(tagNCOLLIFETIME *life, unsigned position)
{
    LifeRegion *r;
    for (r = (LifeRegion *)life->regions; r && !NColTupInRegion((tagNCOLREGION *)r, position); r = r->next)
        ;
    NColRemoveFromTupList((tagNCOLTUPNUMLIST **)&r->uses, position);
}

// The outer bounds can contain gaps. The middle subtree holds overlapping regions.
// @ 0x100c79f0 forced 0,7,8,1,3,5,9,10,11,4,2,6
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *region, unsigned position)
{
    while (region) {
        if (position < region->start)
            region = region->shorter;
        else if (position > region->end)
            region = region->longer;
        else if (NColTupInRegion(region, position))
            return region;
        else
            region = (tagNCOLREGION *)region->field_8;
    }
    return 0;
}

void NColRewriteAsTree(tagNCOLLIFETIME *life);

// @ 0x100c79c0 forced 0,2,1
tagNCOLREGION *NColFindRegion(tagNCOLLIFETIME *life, unsigned position)
{
    if (life->flags & 0x100) {
        NColRewriteAsTree(life);
        life->flags &= ~0x100;
    }
    return NColFindRegionInTree(life->tree, position);
}
