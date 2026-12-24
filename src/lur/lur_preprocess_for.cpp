// Preprocess the operands of a for-loop test before unrolling.
#include "lur.h"

struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;
};

struct LoopEntry {
    char pad_0[8];
    tagBLOCK *block;
};

struct PreheaderInfo {
    char pad_0[8];
    LoopEntry *entry;
};

struct LoopTest {
    char pad_0[0x10];
    Tuple *condition;
};

int LurInvariantTree(tagLOOP *, Tuple *, int);
Tuple *LurChangeToTempVar(Tuple *, Tuple *);
void SduRemoveTree(Tuple *);

static __forceinline bool IsLoopTest(Tuple *t)
{
    if (t->kind != 0x11)
        return false;
    if (t->field_3c)
        return true;
    unsigned opcode = t->opcode;
    if (opcode == 0x54d)
        return true;
    if (opcode <= 0x5bb)
        return false;
    __assume(t != 0);                   // keeps the two halves of the range test apart
    return opcode < 0x71d && opcode != 0x627 && opcode != 0x63f && opcode != 0x6ae && opcode != 0x6af;
}

// @ 0x1008a140 forced 0,1,9,10,18,19,20,25,26,21,22,24,2,3,23/4,5,6,7,8,11,12,13,14,15,16,17; frame align pad; reg _test$1 edx
void LurPreprocessFor(tagLOOP *loop, tagBLOCK *block, Tuple *)
{
    Tuple *test = block->field_20->prev;
    if (!IsLoopTest(test))
        return;
    // As in the original, the first accepted test is assumed to carry a condition record.
    Tuple *condition = ((LoopTest *)test->field_3c)->condition;
    PreheaderInfo *info = (PreheaderInfo *)loop->field_10;
    tagBLOCK *preheader = info->entry->block;
    Tuple *insert = preheader->field_20->prev;
    if (!IsLoopTest(insert))
        return;
    Tuple *next;
    for (Tuple *src = condition->src; src; src = next) {
        next = src->next;
        if (!((1 << src->kind) & 6) || !src->sym->definition)
            continue;
        if (!LurInvariantTree(loop, src, 0))
            continue;
        Tuple *temp = LurChangeToTempVar(insert->prev, src->sym->definition);
        if (temp) {
            SduRemoveTree(src->sym->definition);
            Tuple::ReplaceSrc(condition, src, temp);
        }
    }
}
