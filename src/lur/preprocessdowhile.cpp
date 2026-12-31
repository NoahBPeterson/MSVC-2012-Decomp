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
#include "block.h"

struct tagLOOP;

struct LurExit {
    tagBLOCK *block;
    LurExit *next;
};

struct tagLOOP {
    char pad_0[0x24];
    LurExit *exits;
};

// An arc on a block's predecessor list.
struct tagARC {
    char field_0[4];            // 0x0
    tagARC *nextPred;          // 0x4
    tagBLOCK *src;              // 0x8
};


void __fastcall LurOptimizeBlock(tagLOOP *loop, tagBLOCK *block);

__declspec(noinline) int __fastcall LurIsExitBlock(tagLOOP *loop, tagBLOCK *block)
{
    LurExit *e = loop->exits;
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
    for (tagARC *p = e; p; p = p->nextPred)
        n++;
    if (n != 1)
        return;

    // Reload the predecessor list so c2 keeps the loop test at the top (a jump
    // into it after the count) instead of rotating it to the bottom; that keeps
    // the block order identical to the original.
    e = block->preds;
    while (e) {
        x = e->src;
        if (LurIsExitBlock(loop, x))
            LurPreProcessDoWhile(loop, x);
        e = e->nextPred;
    }
}
