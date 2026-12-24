// Restores the registers a block killed: finds the wrap region covering the
// live registers and extends or splits it at the block's terminating location.
// build: ltcg /Ob1
#include "unwind.h"

struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *first;       // 0x1c
    Tuple *last;        // 0x20
    long generated;     // 0x24
    long killed;        // 0x28
    long liveIn;        // 0x2c
    long liveOut;       // 0x30
};
struct tagFUNC {
    char field_0[0xbc];
    tagWRAPLST *regions;
};

int UWShouldEmitEpilogUnwind();
tagFUNCLOC *UWGetTerminatingFuncLoc(Tuple *);
tagWRAPRGN *UWFindWrapParentRegion(tagWRAPRGN *, long);
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *, tagFUNCLOC *, long, int);
tagWRAPRGN *UWCreateWrapRegionDelta(tagWRAPRGN *, long, tagFUNCLOC *, long);

// The bodies of 0x100b29e0 and 0x101985f0, matched in their own files: the original's link knew that they leave edx alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) Tuple *UWGetNextNormalTuple(Tuple *t)
{
    t = Tuple::FindNextInstr(t);
    if (t && t->opcode == 0x54e)
        return Tuple::FindNextInstr(t);
    return t;
}

// @ 0x10198560 forced 0,6,7,8,11,14,15,17,12,13,16/1,2,3,4,5,9,10; frame align pad
tagWRAPRGN *__fastcall UWShrinkWrapRestore(tagFUNC *func, tagBLOCK *block, tagWRAPRGN *region)
{
    long mask = block->liveOut;
    Tuple *t;
    if (UWShouldEmitEpilogUnwind()) {
        tagBLOCK *next = block->next;
        if (next) {
            Tuple *u = Tuple::FindNextInstrBB(next->first);
            if (u && u->kind == 0xf && !Tuple::FindNextInstrBB(u))
                t = next->last;
            else
                t = block->last;
        } else
            t = block->last;
    } else
        t = block->last;
    tagFUNCLOC *end = UWGetTerminatingFuncLoc(t);
    region->end = end;
    if (region->parent)
        region = UWFindWrapParentRegion(region->parent, mask);
    else if (region->mask)
        region = func->regions->region;
    if (region->mask != mask) {
        long added = ~region->mask & mask;
        if (UWGetNextNormalTuple(end->tuple))
            return UWCreateWrapRegionDelta(region, added, end + 1, mask);
        return 0;
    }
    if (UWGetNextNormalTuple(end->tuple))
        return UWCreateNewWrapRegion(region, end + 1, mask, 1);
    return 0;
}
