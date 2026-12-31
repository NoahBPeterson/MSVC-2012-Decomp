// Gives the new block of a split the count of the old one, or the taken count of the branch before a jump.
#include "block.h"
#include "symbol.h"
#include "tuple.h"
struct tagPROBEINFO;
struct tagARC;
struct tagARC {
    tagARC *nextSucc;
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
    int field_10;
    int field_14;
    __int64 count;
    bool counted;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagPROBEINFO {
    char field_0[0x20];
    __int64 taken;
    __int64 notTaken;
};
#define IS_CBRANCH_OP(op) \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f && \
                        (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))

// The kind goes through an asserted value: c2 gives it a register of its own, which `prev` then avoids, and folds the
// read into the compare afterwards. The assertion is invented.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);
    return kind;
}

// @ 0x1020ec70 exact
void PogoFgSplitBlock(tagBLOCK *block, tagBLOCK *old, Tuple *t)
{
    __int64 count = old->count;
    unsigned char kind = t->kind;
    if (kind == 0x19 || kind == 0x1a || (kind == 0x11 && !IS_CBRANCH(t))) {
        Tuple *prev = Tuple::FindPrevInstr(t);
        if (prev && KindOf(prev) == 0x11 && IS_CBRANCH(prev) && prev->probe)
            count = prev->probe->notTaken;
    }
    block->count = count;
    block->profiled = 1;
}
