// More of the new register allocator's small helpers: whether a position is a region's load point, the
// tuple on a list that stands for a symbol, whether a block is being added to a loop's cluster, and the
// end of a candidate's dead-store list.
#include "fleet/ncolor_s003.h"

struct tagNCOLDDSSYM;

// One tuple position a region covers, in the region's list at field_1c[1].
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    unsigned position;                              // 0x14
    int field_18;
    unsigned char flags;                            // 0x1c
};

// A basic block. Only what the allocator reads here is named.
struct tagBLOCK {
    char pad[0xac];
    int field_ac;
};

struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    tagSYM *sym;                                    // 0xc: the symbol this entry stands for
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    tagNCOLDDSSYM *ddsList;                         // 0x38: the symbol's DDS list head
    int field_3c;
    int field_40;
    int field_44;
};

int NColAppearsInLoop(tagBLOCK *block);
void NColDdsDeleteListItem(tagNCOLDDSSYM *d);

// Is position a load point of the region: does its list of covered tuple positions have an entry for it
// whose flag bit 0 is clear?
// @ 0x1006b640 forced 0,4,5,8,1,2,6,7,3
int NColIsLoadPoint(tagNCOLREGION *region, unsigned position)
{
    for (tagNCOLTUPRGN *p = (tagNCOLTUPRGN *)region->field_1c[1]; p; p = p->next)
        if (p->position == position && (p->flags & 1) == 0)
            return 1;
    return 0;
}

// The first tuple on t's list that stands for sym: a register operand whose own list is empty and whose
// symbol's field_c is sym; t itself when the list ends without one.
// @ 0x1009b0b0 forced 0,5,1,2,3,6,4
Tuple *NColFindAppearOnList(Tuple *t, tagSYM *sym)
{
    while (t) {
        if (t->kind == KIND_REG && t->field_28 == 0 && ((tagSYM *)t->field_24)->sym == sym)
            break;
        t = t->next;
    }
    return t;
}

// Clear a candidate's dead-store state: its DDS list is deleted when there is one, and the four fields
// that follow are cleared.
// @ 0x1017ad50 forced 0,2,1
void NColDdsDeleteCand(tagSYM *sym)
{
    if (sym->ddsList)
        NColDdsDeleteListItem(sym->ddsList);
    sym->field_3c = 0;
    sym->field_40 = 0;
    sym->field_44 = 0;
    sym->ddsList = 0;
}

// Is block being added to the cluster of a loop body: its field_ac is set and the block does not appear
// in the loop? (flag is not read here.)
// @ 0x1018a120 open other: byte-exact with the original's block order forced (0,1,3,2), but not a layout function unforced: with its own order c2 drops the xor esi, esi the original has before inc esi
int NColAddingLoopBodyToCluster(tagBLOCK *block, unsigned flag)
{
    int result = 0;
    if (block->field_ac != 0 && NColAppearsInLoop(block) == 0)
        result = 1;
    return result;
}

// Does the instruction's operand list name no memory? (operand kinds 2 and 6 are the ones that do. c2's
// own block move is switched off, the second forced line: it would stand the loop's exit right behind the
// test, where c2 drops the xor eax, eax.)
// @ 0x101a9d60 forced 0,4,5,1,2,3,7,8,6; blockmove L0#2 off
int NColDefContainsNoMem(Tuple *instr)
{
    for (Tuple *t = instr->src; t; t = t->next)
        if (t->kind == 2 || t->kind == 6)
            return 0;
    return 1;
}
