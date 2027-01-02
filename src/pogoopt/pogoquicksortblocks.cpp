// Quicksorts blocks by count, highest first, ties by their order.
#include "arc.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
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
