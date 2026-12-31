// Quicksorts blocks by count, highest first, ties by their order.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
struct tagSYMBOL;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *sink;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10[3];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int order;
    char pad_bc[0xd0 - 0xbc];
    __int64 count;
};
struct tagGRAPH;
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    char pad_c[0x48 - 0xc];
    int lineBase;
    char pad_4c[0xe4 - 0x4c];
    int flags;
};
struct TRACEBLOCK {
    TRACEBLOCK *next;
    tagBLOCK *block;
};
struct tagTRACE {
    tagTRACE *next;
    TRACEBLOCK *blocks;
};
struct tagREGION {
    int field_0;
    int kind;
    int field_8[2];
    tagREGION *parent;
    char pad_14[0x5c - 0x14];
    Tuple *begin;
};
// @ 0x10216390 forced 0,12,1,2,3,4,5,6,7,8,9,10,11,13; shrinkwrap off
void PogoQuickSortBlocks(tagBLOCK **blocks, long lo, long hi)
{
    while (lo >= 0 && lo < hi) {
    long mid = (lo + hi) / 2;
    tagBLOCK *tmp = blocks[lo];
    blocks[lo] = blocks[mid];
    blocks[mid] = tmp;
    long last = lo;
    for (long i = lo + 1; i <= hi; i++) {
        tagBLOCK *b = blocks[i];
        if (b->count > blocks[lo]->count || b->count == blocks[lo]->count && b->order < blocks[lo]->order) {
            last++;
            tmp = blocks[last];
            blocks[last] = b;
            blocks[i] = tmp;
        }
    }
    tmp = blocks[lo];
    blocks[lo] = blocks[last];
    blocks[last] = tmp;
    PogoQuickSortBlocks(blocks, lo, last - 1);
    lo = last + 1;
    }
}
