// build: ltcg
// LurPreProcessDoWhile (lur.obj): preprocess a do-while loop header block.
//
// Compiles to the original byte-for-byte except for the 4-byte stack-alignment
// pad: the original pushes ecx first and pops it last
//   push ecx / push esi / push edi   ...   pop edi / pop esi / pop ecx
// That pad is a whole-program layout decision (c2force `frame:align=pad`); no
// source of this function produces it, so this stays `open`.
// Registers, instruction order and block order otherwise match exactly; the
// branch targets sit one byte lower here only because the pad is missing.
#include "arc.h"
#include "loop.h"
#include "block.h"




// An arc on a block's predecessor list.
void __fastcall LurOptimizeBlock(tagLOOP *loop, tagBLOCK *block);

__declspec(noinline) int __fastcall LurIsExitBlock(tagLOOP *loop, tagBLOCK *block)
{
    tagBLOCKLIST *e = loop->exits;
    while (e) {
        if (e->block == block)
            return 1;
        e = e->next;
    }
    return 0;
}

// @ 0x101d3220 forced frame align pad
void __fastcall LurPreProcessDoWhile(tagLOOP *loop, tagBLOCK *block)
{
    tagARC *e;
    int n;
    tagBLOCK *x;

    LurOptimizeBlock(loop, block);

    e = block->preds;
    n = 0;
    for (tagARC *p = e; p; p = p->nextIn)
        n++;
    if (n != 1)
        return;

    // Reload the predecessor list so c2 keeps the loop test at the top (a jump
    // into it after the count) instead of rotating it to the bottom; that keeps
    // the block order identical to the original.
    e = block->preds;
    while (e) {
        x = e->source;
        if (LurIsExitBlock(loop, x))
            LurPreProcessDoWhile(loop, x);
        e = e->nextIn;
    }
}
