// Widen the loop comparison together with a matching entry or zero-trip test.
#include "lur.h"

struct EntryEdge {
    char field_0[8];
    tagBLOCK *block;
};
struct EntryList {
    char field_0[8];
    EntryEdge *edge;
};

int LurIsWideningComparison(tagLOOP *, Tuple *);
int LurWidenComparison(tagLOOP *, Tuple *);
int LurIsZeroTripTestOfAnInnerLoop(Tuple *, tagLOOP *, tagLOOP *&);

static __forceinline int IsSkippedInstr(Tuple *p)
{
    __assume(p != 0); // Read below. Keep the test at the top of the loop.
    return (p->flags & TUPLE_IS_INSTR) && p->opcode == 0x52a;
}

static __forceinline int IsBranch(Tuple *p)
{
    if (p->kind != 0x11)
        return 0;
    if (p->condSetterList)
        return 1;
    unsigned op = p->opcode;
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op >= 0x71d)
        return 0;
    return op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x1004a170 forced 0,1,34,2,3,4,5,6,8,9,31,32,33,17,18,19,20,22,23,7,21/10,11,12,13,14,15,16,24,25,26,27,28,29,30; shrinkwrap off; reg branch ecx
int LurTryWidenComparison(tagLOOP *loop, Tuple *t)
{
    if (!LurIsWideningComparison(loop, t))
        return 0;
    Tuple *branch;
    tagLOOP *inner;
    int found = 0;
    if ((loop->flags_4c & 2) && (tagBLOCK *)t->field_2c == loop->latch) {
        EntryList *entry = (EntryList *)loop->field_10;
        branch = entry->edge->block->field_20->prev;
        while (IsSkippedInstr(branch))
            branch = branch->prev;
        found = IsBranch(branch);
    }
    if (!found && LurIsZeroTripTestOfAnInnerLoop(t, loop, inner)) {
        branch = inner->latch->field_20->prev;
        while (IsSkippedInstr(branch))
            branch = branch->prev;
        found = IsBranch(branch);
    }
    if (found) {
        Tuple *other = branch->prev;
        if (!LurIsWideningComparison(loop, other))
            return 0;
        LurWidenComparison(loop, other);
    }
    LurWidenComparison(loop, t);
    return 1;
}
