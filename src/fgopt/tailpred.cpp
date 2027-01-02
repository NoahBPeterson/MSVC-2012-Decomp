// FgEliminateTailRecursionsInPredecessors (fgopt.obj).
#include "arc.h"
#include "block.h"
struct tagFUNC;
unsigned char __fastcall FgEliminateTailRecursionInBlock(tagFUNC *f, tagBLOCK *b);

// The accumulator stays 32 bits wide until the final mask.
// @ 0x10189260 forced frame align on
unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b)
{
    unsigned found = 0;
    tagARC *p = b->preds;
    while (p) {
        tagARC *next = p->nextIn;
        found |= FgEliminateTailRecursionInBlock(f, p->source);
        p = next;
    }
    return found & 1;
}
