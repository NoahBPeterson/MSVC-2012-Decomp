// Small walks of the new register allocator: the parent chain of a hot zone, a tup-number list, the range
// a tup falls in, the block nest, and the physical register assigned where a value appears.
#include "ncolor.h"

struct tagNCOLLIFETIME;

// A run of tups in one region, chained off tagNCOLREGION::field_10 (the shared header types that field int;
// NColOnlySingletonTupRgns reads it as the head of this chain).
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                        // 0x0
    int field_4;
    unsigned start;                             // 0x8: first tup of the range
    unsigned end;                               // 0xc: last tup of the range, inclusive
};

// A chain of tup numbers.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                    // 0x0
    unsigned num;                               // 0x4
};

// Hot zones. hotzones.cpp names offset 0 left; NColHotZoneIsParent walks this chain looking for a given
// zone, so it is named parent here.
struct tagHOTZONE {
    tagHOTZONE *parent;                         // 0x0
};

// A node of the per-block nesting chain reached via block+0xc (lur.h's BlockNest): the block each node
// names is at 0xc.
struct BlockNest {
    BlockNest *next;                            // 0x0
    char field_4[8];
    tagBLOCK *nested;                           // 0xc
};

// A basic block; only what these functions read is named.
struct tagBLOCK {
    char pad[0xc];
    BlockNest *nests;                           // 0xc
};

tagNCOLREGION *NColFindRegion(tagNCOLLIFETIME *, unsigned);

// Is photz one of the zones on the parent chain that starts at photzWalk?
// @ 0x10082270 forced 0,3,4,1,5,6,7,2
int NColHotZoneIsParent(tagHOTZONE *photz, tagHOTZONE *photzWalk)
{
    for (; photzWalk; photzWalk = photzWalk->parent)
        if (photz == photzWalk)
            return 1;
    return 0;
}

// Unlink from the list whose link is *pptnl the entry whose number is num. The link is the entry's first
// member, so &entry->next is the entry itself. (Byte-exact with one copy propagation switched off, the
// forced line: with it, c2 reads the next entry through the old one and repeats the first load on entry.)
// @ 0x1009adf0 forced copyprop L3#12 off
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **pptnl, unsigned num)
{
    tagNCOLTUPNUMLIST *ptnl;
    while ((ptnl = *pptnl) != 0 && ptnl->num != num)
        pptnl = &ptnl->next;
    *pptnl = (*pptnl)->next;
}

// The symbol of the physical register assigned to reg where its lifetime's region appears: the first symbol
// of the region NColFindRegion finds, and nothing when there is none.
// @ 0x100c79a0 exact
tagSYM *NColGetPhysregAssignedAtAppear(unsigned reg, tagNCOLLIFETIME *plife)
{
    tagNCOLREGION *region = NColFindRegion(plife, reg);
    if (!region)
        return 0;
    return (tagSYM *)region->field_1c[0];
}

// Reverse a tup-number list, and return its new head.
// @ 0x100c7ee0 exact
tagNCOLTUPNUMLIST *NColReverseTupNumList(tagNCOLTUPNUMLIST *ptnl)
{
    tagNCOLTUPNUMLIST *prev = 0;
    while (ptnl)
    {
        tagNCOLTUPNUMLIST *next = ptnl->next;
        ptnl->next = prev;
        prev = ptnl;
        ptnl = next;
    }
    return prev;
}

// Is pblkSucc one of the blocks named in pblk's nesting chain? (c2's own block move is switched off, the
// second forced line: it would stand the exit right behind the test, where c2 drops the xor eax, eax.)
// @ 0x10187420 forced 0,3,4,1,2,6,7,5; blockmove L0#2 off
int NColBlIsSucc(tagBLOCK *pblkSucc, tagBLOCK *pblk)
{
    for (BlockNest *nest = pblk->nests; nest; nest = nest->next)
        if (nest->nested == pblkSucc)
            return 1;
    return 0;
}

// The range after prgn in which tup lies: the last range whose start is not above tup.
// Testing the first link before the do loop puts the empty check at the top.
// @ 0x10187480 exact
tagNCOLTUPRGN *NColFindNearestRange(tagNCOLTUPRGN *prgn, unsigned tup)
{
    tagNCOLTUPRGN *next = prgn->next;
    if (!next)
        return prgn;
    do {
        if (next->start > tup)
            return prgn;
        prgn = next;
    } while ((next = prgn->next) != 0);
    return prgn;
}

// Does every range of the region cover one tup?
// @ 0x101a7e50 forced 0,3,4,1,5,2,6,7
int NColOnlySingletonTupRgns(tagNCOLREGION *preg)
{
    for (tagNCOLTUPRGN *prgn = (tagNCOLTUPRGN *)preg->field_10; prgn; prgn = prgn->next)
        if (prgn->start != prgn->end)
            return 0;
    return 1;
}
