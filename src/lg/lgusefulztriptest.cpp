// build: ltcg
// Whether a zero-trip test in front of a loop is worth keeping, and inverts the jump when the loop body follows at once.
#include "block.h"
#include "tuple.h"
struct tagLOOP;
struct tagARC;
struct BlockList {
    struct tagBLOCK *block;
    BlockList *next;
};
struct tagLOOP {
    int field_0;
    int field_4;
    tagLOOP *parent;
    tagBLOCK *field_c;
    tagBLOCK *field_10;
    tagBLOCK *header;
    tagBLOCK *field_18;
    tagBLOCK *field_1c;
    int field_20;
    BlockList *exits;
    char field_28[0x4c - 0x28];
    unsigned flags;
};
struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    tagBLOCK *block;
    int field_10;
    int field_14;
    __int64 count;
    unsigned char counted;
    char field_21[3];
    int field_24;
};
struct tagGRAPH;
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
tagBLOCK *FgJumpInvert(tagBLOCK *, tagFUNC *);
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
static __forceinline int IsCondJump(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}
static __forceinline int IsPlainBranch(Tuple *t)
{
    return t->kind == 0x11 && t->field_3c == 0 && !IsCondJump(t->opcode);
}
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
// @ 0x10102a90 forced 0,1,4,5,6,7,8,14,17,27,28,18,19,20,15,16,2,3,26/9,10,11,12,13,21,22,23,24,25; frame align pad; reg _t$1 ecx; reg t292 eax
int LgUsefulZtripTest(tagFUNC *func, tagLOOP *loop, tagBLOCK *pre, tagBLOCK *header)
{
    if (Tuple::FindPrevInstrBB(header->last->prev))
        return 1;
    tagBLOCK *b = pre->next;
    if (header == b) {
        header->loop = loop->parent;
        loop->field_18 = pre;
        FgJumpInvert(pre, func);
        return 0;
    }
    for (;;) {
        Tuple *t = b->last->prev;
        if (!IsPlainBranch(t) || Tuple::FindPrevInstrBB(t))
            break;
        b = b->next;
        if (b == header)
            return 0;
    }
    Tuple *t = header->first->prev;
    if (t->kind == 0x11 && (t->field_3c || IsCondJump(t->opcode))) {
        tagARC *taken, *notTaken;
        FgTakenNotTaken(header->prev, &taken, &notTaken);
        if (taken->block->loop == header->loop->parent)
            return 0;
    }
    return 1;
}
