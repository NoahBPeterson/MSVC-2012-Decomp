// build: ltcg
#include "tuple.h"

// LpCanonicalizeLoops (loop.obj)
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

unsigned char FbvTestBit(tagBV *, unsigned long);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);

// @ 0x101082b0 forced 0,1,2,3,4,15,16,25,26,27,5,6,7,8,9,11,12,13,14,10,17,18,19,20,22,23,24/21; conv ?FgRedirectTransfer@@YIXPAUtagFUNC@@PAUtagARC@@PAUtagBLOCK@@@Z dead=0; frame align pad
int __fastcall LpCanonicalizeLoops(tagFUNC *func)
{
    int changed = 0;
    for (tagBLOCK *block = func->graph->dfoHead; block; block = block->dfoNext) {
        if (block->number == -1)
            continue;
        int backEdges = 0;
        tagBLOCK *header = block;       // where the back edges go from now on
        tagBLOCK *split;
        tagARC *next;
        for (tagARC *arc = block->incoming; arc; arc = next) {
            next = arc->nextIn;
            tagBLOCK *source = arc->source;
            if (source->number == -1 || !IsInSet(source->dominators, block->number))
                continue;
            if (++backEdges <= 1)
                continue;
            changed = 1;
            Tuple *label = Tuple::MakeBlock();
            label->line = header->marker->line;
            Tuple::InsertBefore(header->marker, label);
            split = FgInsertBlock(func, header, label, header->marker);

            // The new block takes what enters from outside the loop.
            int flag = 1;
            unsigned __int64 weight = 0;
            tagARC *nextEntry;
            for (tagARC *entry = block->incoming; entry; entry = nextEntry) {
                tagBLOCK *from = entry->source;
                nextEntry = entry->nextIn;
                if (from->number != -1 && !FbvTestBit(from->dominators, block->number)) {
                    if (!entry->field_20)
                        flag = 0;
                    weight += entry->weight;
                }
            }
            split->field_bc = block->field_bc ? flag : 0;
            split->weight = weight + arc->weight;
            FgRedirectTransfer(func, arc, split);
            FgChangeSink(arc, split, func);
            FgAddArc(func, split, header);
            header = split;
        }
        if (backEdges > 1) {
            for (tagARC *arc = block->incoming; arc; arc = next) {
                tagBLOCK *source = arc->source;
                next = arc->nextIn;
                if (source->number == -1 || FbvTestBit(source->dominators, block->number))
                    continue;
                if (header->prev != source)
                    FgRedirectTransfer(func, arc, split);
                FgChangeSink(arc, header, func);
            }
        }
    }
    return changed;
}
