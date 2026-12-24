#include "tuple.h"

// ---- LpCanonicalizeLoops (loop.obj) ----
// Gives a natural loop with several back edges one canonical entry block.

struct tagBLOCK;
struct tagARC;
struct tagBV;
struct tagNATURALLOOP;

struct tagARC {
    tagARC *nextOut;                // 0x00
    tagARC *nextIn;                 // 0x04
    tagBLOCK *source;               // 0x08
    tagBLOCK *destination;          // 0x0c
    char field_10[8];
    unsigned __int64 weight;        // 0x18
    unsigned char field_20;         // 0x20
};

struct tagBV {
    unsigned __int64 *words;        // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *incoming;               // 0x08
    char field_c[8];
    tagBLOCK *dfoNext;              // 0x14: the next block in depth-first order
    char field_18[4];
    Tuple *marker;                  // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x78];
    tagBV *dominators;              // 0x9c
    char field_a0[0x10];
    tagNATURALLOOP *loop;           // 0xb0
    int field_b4;                   // 0xb4
    int number;                     // 0xb8
    unsigned char field_bc;         // 0xbc
    char field_bd[0x13];
    unsigned __int64 weight;        // 0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
    char field_8[4];
    tagBLOCK *dfoHead;              // 0x0c
};

struct tagFUNC {
    void *symbol;                   // 0x00
    int field_4;
    tagFLOWGRAPH *graph;            // 0x08
};

extern const unsigned __int64 BIT_masks[];

// Whether the block-number bit is set in a block set.
static __forceinline int IsInSet(tagBV *set, unsigned long bit)
{
    return (((unsigned __int64 *)set->words)[bit >> 6] & BIT_masks[bit & 0x3f]) != 0;
}

tagBV *FbvTestBit(tagBV *, unsigned long);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);

// @ 0x101082b0 open 86% regalloc: the original saves ebx/esi at the entry where ours shrink-wraps them, and has one more frame slot (0x2c against 0x28); the first walk's bit test is inlined in both, the later ones call FbvTestBit in both
int __fastcall LpCanonicalizeLoops(tagFUNC *func)
{
    int changed = 0;
    for (tagBLOCK *block = func->graph->dfoHead; block; block = block->dfoNext) {
        if (block->number == -1)
            continue;
        tagARC *arc = block->incoming;
        tagBLOCK *cur = block;
        tagBLOCK *split = 0;
        int n = 0;
        if (!arc)
            continue;
        do {
            tagARC *next = arc->nextIn;
            tagBLOCK *pred = arc->source;
            if (pred->number != -1 && IsInSet(pred->dominators, block->number)) {
                n++;
                if (n > 1) {
                    changed = 1;
                    Tuple *t = Tuple::MakeBlock();
                    t->line = cur->marker->line;
                    Tuple::InsertBefore(cur->marker, t);
                    split = FgInsertBlock(func, cur, t, cur->marker);
                    unsigned __int64 weight = 0;
                    int flag = 1;
                    for (tagARC *a = block->incoming; a; a = a->nextIn) {
                        if (a->source->number == -1 ||
                            !FbvTestBit(a->source->dominators, block->number)) {
                            weight += a->weight;
                            flag &= a->field_20 != 0;
                        }
                    }
                    split->field_bc = (block->field_bc == 0 ? 0 : 0xff) & flag;
                    split->weight = weight;
                    FgRedirectTransfer(func, arc, split);
                    FgChangeSink(arc, cur, func);
                    FgAddArc(func, cur, split);
                    cur = split;
                }
            }
            arc = next;
        } while (arc);
        if (n > 1) {
            for (tagARC *a = block->incoming; a; a = a->nextIn) {
                tagBLOCK *pred = a->source;
                if (pred->number != -1 && FbvTestBit(pred->dominators, block->number)) {
                    if (cur->prev != pred)
                        FgRedirectTransfer(func, a, split);
                    FgChangeSink(a, cur, func);
                }
            }
        }
    }
    return changed;
}
