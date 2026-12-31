// LoptSaveSubsumeInductionVariableInfo (globlopt.obj): when the loop adds to an induction variable with an add whose
// candidate (the add or subtract that undoes it) dominates the loop's instruction, keep a copy of the candidate on the
// loop, its first operand replaced by the value that operand has in the region when that is another tuple.
// Tuple::Copy's pool argument is a tagMEMPOOL enum in the public symbol, not the int of the shared header.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(src)

enum tagMEMPOOL { MP_HEAP = 0 };

struct tagSYM;


// The uses of a symbol that add to or subtract from it.
struct AddSubUse {
    int field_0;
    Tuple *add;                                    // +4
};

struct tagSYM {
    char pad_0[0x5c];
    AddSubUse *uses;                               // +0x5c
};

struct LoopBlock {
    int field_0;
    Tuple *next;                                   // +4
    char pad_8[0x1c - 8];
    Tuple *first;                                  // +0x1c
    Tuple *last;                                   // +0x20
};

// What the loop keeps for a candidate: the copy and the next entry of the list at +0x30 of the loop.
struct SubsumeInfo {
    SubsumeInfo *next;                             // +0
    Tuple *tuple;                                  // +4
};

struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    LoopBlock *block;                              // +0x10
    char pad_14[0x28 - 0x14];
    int field_28;                                   // +0x28
    Tuple *field_2c;                                // +0x2c: what the candidate has to dominate
    SubsumeInfo *subsumed;                          // +0x30
};

// The byte at +0x25 of a tuple, through the word at +0x24: what it says is not known (4 is tested below).
static __forceinline unsigned char field25(Tuple *t)
{
    return ((unsigned char *)&t->field_24)[1];
}

unsigned char LoptIsInductionVariable(Tuple *t);
unsigned char GoptInstrDominates(Tuple *a, Tuple *b);
Tuple *LoptGetRegionConstantValue(Tuple *t, tagLOOP *loop);
char *getmem(unsigned kind, unsigned size);

// @ 0x10159710 forced 0,17,1,16,2,15,3,4,5,6,7,8,10,11,13,14,12,9~; frame align pad
// body is the original's; left: the loop's block is reloaded from its slot on the ways back where the original keeps
// it in ebx (and takes ebx again after the candidate's uses), and the compare of the value stands in a register
// where the original compares in memory; no reg or prio line on _b$1 made it a layout function
void LoptSaveSubsumeInductionVariableInfo(tagLOOP *loop)
{
    if (loop->field_28 == 0)
        return;
    LoopBlock *b = loop->block;
    for (Tuple *t = b->first->next; t != b->last; t = t->next) {
        if (t->opcode != 0x510)
            continue;
        if (!LoptIsInductionVariable(t->dst))
            continue;
        AddSubUse *use = t->dst->sym->uses;
        if (!use || use->field_0 != 0)
            continue;
        Tuple *add = use->add;
        if (field25(add) != 4)
            continue;
        Tuple *cand = add->prev;
        if (field25(cand) != 4)
            continue;
        if (cand->opcode != 0x52c && cand->opcode != 0x52d)
            continue;
        if (!GoptInstrDominates(cand, loop->field_2c))
            continue;
        SubsumeInfo *info = (SubsumeInfo *)getmem(0xc, 8);
        Tuple *copy = Tuple::Copy(cand, MP_HEAP);
        Tuple *value = LoptGetRegionConstantValue(Read_src(copy)->next, loop);
        if (value != Read_src(copy)->next)
            Tuple::ReplaceSrc(copy, Read_src(copy)->next, value);
        info->tuple = copy;
        info->next = loop->subsumed;
        loop->subsumed = info;
    }
}
