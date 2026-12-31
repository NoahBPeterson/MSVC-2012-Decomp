// Adds the counts of the branches and calls of a merged copy into the matching instructions of the kept one.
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
    char field_30[0x19];
    unsigned char flags;
};
#define IS_CBRANCH_OP(op) \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f && \
                        (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
// @ 0x1020b440 forced 0,2,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32
void PogoFgFixMerge(Tuple *from, Tuple *fromEnd, Tuple *to, Tuple *toEnd, Tuple *skip)
{
    while (!(from->flags & 1))
        from = from->next;
    if (from == fromEnd)
        return;
    do {
        do
            to = to->next;
        while ((!(to->flags & 1) && to != toEnd) || to == skip);
        if (from->kind == 0x11 && IS_CBRANCH(from)) {
            tagPROBEINFO *a = from->probe;
            tagPROBEINFO *b = to->probe;
            if (a) {
                b->taken += a->taken;
                b->notTaken += a->notTaken;
            }
        } else if (from->kind == 0xe) {
            tagPROBEINFO *a = from->probe;
            tagPROBEINFO *b = to->probe;
            if (a && b && (a->flags & 1) && (b->flags & 1) && (a->flags & 2) && (b->flags & 2))
                b->notTaken += a->notTaken;
        }
        do
            from = from->next;
        while (!(from->flags & 1) && from != fromEnd);
    } while (from != fromEnd);
}
