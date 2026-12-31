// FgEliminateTailRecursionsInPredecessors (fgopt.obj).
#include "block.h"
struct tagFUNC;
struct tagARC {
    char pad_0[4];
    tagARC *next;               // 4
    tagBLOCK *block;              // 8
};

unsigned char __fastcall FgEliminateTailRecursionInBlock(tagFUNC *f, tagBLOCK *b);

// The accumulator stays 32 bits wide until the final mask.
// @ 0x10189260 forced frame align on
unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b)
{
    unsigned found = 0;
    tagARC *p = b->preds;
    while (p) {
        tagARC *next = p->next;
        found |= FgEliminateTailRecursionInBlock(f, p->block);
        p = next;
    }
    return found & 1;
}
