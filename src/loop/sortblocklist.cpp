#include "block.h"
struct BlockList {
    tagBLOCK *block;
    BlockList *next;
    BlockList *prev;
};
struct tagNATURALLOOP {
    char field_0[0xc];
    BlockList *blocks;
};
char *getmem(unsigned pool, unsigned size);

// Sorts the blocks of a loop by their number.
// @ 0x10187fc0 forced 0,1,3,5,6,7,8,9,10,11,12,13,14,15,16,17,2,4
void LpSortBlockList(tagNATURALLOOP *loop)
{
    int high = 0;
    int low = 0x7fffffff;
    BlockList *b;
    for (b = loop->blocks; b; b = b->next) {
        int number = b->block->number;
        high = high > number ? high : number;
        low = low < number ? low : number;
    }
    unsigned count = high - low + 1;
    BlockList **sorted = (BlockList **)getmem(8, count * sizeof(BlockList *));
    for (b = loop->blocks; b; b = b->next)
        sorted[high - b->block->number] = b;
    loop->blocks = 0;
    for (unsigned i = 0; i < count; i++)
        if (sorted[i]) {
            sorted[i]->next = loop->blocks;
            if (loop->blocks)
                loop->blocks->prev = sorted[i];
            loop->blocks = sorted[i];
        }
}
