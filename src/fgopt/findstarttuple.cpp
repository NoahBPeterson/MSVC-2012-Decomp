// Scan backwards at most 30 tuples. A boundary excludes the current
// tuple, whereas a mergeable conditional branch starts the range.
#include "tuple.h"
#include "context.h"

int __fastcall PogoFgTailMergeCondBranch(Tuple *);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x100b8c60 forced 0,1,5,6,7,8,9,21,22,10,11,12,20,23,26,13,14,2,3,4,25,24/15,16,17,18,19
Tuple *__fastcall FgDagFindStartTuple(Tuple *t, Tuple *limit)
{
    int i = 0;
    do {
        t = t->prev;
        if ((t->kind == 0x16 && t->opcode != 0x59e && t->opcode != 0x5a0 && t->opcode != 0x597)
            || t == limit || t->kind == 0x17 || t->kind == 0x19 || t->kind == 0xf
            || (t->kind == 0x11 && (t->flags & 8))) {
            t = t->next;
            break;
        }
        if (t->kind == 0x11 && (t->field_3c || IsBranchOpcode(t->opcode)) && tlsContext.favorSpeed) {
            if (tlsContext.profileMode == 2 && !PogoFgTailMergeCondBranch(t))
                t = t->next;
            break;
        }
    } while (++i < 30);
    return t;
}
