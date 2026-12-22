// build: ltcg
// Moving a load into a register whose availability changed.
#include "tuple.h"

struct NColRange {
    NColRange *next;
    int field_4;
    unsigned lo, hi;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    int field_4[3];
    NColRange *ranges;
};
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;
    char pad_c[0x40];
    unsigned flags;
};
struct BlockInfo {
    char pad_0[0x24];
    unsigned last;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockInfo *blocks;
    char pad_f64c[8];
    // Preserve the second table read after testing the branch.
    Tuple **volatile instructions;
};
__declspec(thread) AllocatorTls tls_0;

// As in compare.cpp. The link sees that the tuple position remains in edx.
__declspec(noinline) int NColTupInOtherRegion(tagNCOLREGION *region, unsigned pos)
{
    while (region) {
        for (NColRange *r = region->ranges; r; r = r->next)
            if (pos >= r->lo && pos <= r->hi)
                return 1;
        region = region->next;
    }
    return 0;
}
struct tagNCOLTUPRGN;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
void NColInsertTupRegion(tagNCOLREGION *, unsigned, unsigned);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, unsigned, unsigned);

// A branch without a condition list still takes one when its opcode is 0x54d or a conditional machine jump.
static __forceinline int IsConditionalJump(unsigned opcode)
{
    if (opcode == 0x54d) return 1;
    if (opcode <= 0x5bb) return 0;
    if (opcode >= 0x71d) return 0;
    if (opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af) return 0;
    return 1;
}

// @ 0x100c9a40 forced 0,1,2,10,11,12,13,14,15,17,3,4,16/5,6,7,8,9
int NColRepositionLoad(tagSYM *sym, unsigned position, unsigned a3, unsigned block,
                       tagNCOLLIFETIME *life, tagNCOLREGION *r1, tagNCOLREGION *r2)
{
    Tuple *t = tls_0.instructions[position];
    // As in select.cpp, keep the branch mask as a value before checking the kind.
    // The operand kinds here are in the 0..31 domain of that mask.
    unsigned mask = (1u << t->kind) & 0xa0000;
    __assume(mask <= 0xa0000);
    if (!mask || t->kind != 0x11)
        return 0;
    if (!t->condSetterList && !IsConditionalJump(t->opcode))
        return 0;
    if (tls_0.instructions[tls_0.blocks[block].last + 1]->kind != KIND_LABEL)
        return 0;
    if (!NColFindFirstOverlappingAvailRegion(sym, position, position))
        return 0;
    if (NColTupInOtherRegion(life->regions, position))
        return 0;
    if (NColTupInOtherRegion(r2, position))
        return 0;
    if (NColPhysregInOprList(t->src, position, sym))
        return 0;
    NColInsertTupRegion(r1, position, position);
    NColAddLoad(r1, position, 0, a3, 0x10);
    life->flags |= 0x100;
    return 1;
}
