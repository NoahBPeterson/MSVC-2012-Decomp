#include "fesymbol.h"
struct Location {
    tagSYMBOL *function;
    unsigned long start;
    unsigned long end;
    Location *next;
};
struct tagLOCBLK {
    short kind;
    char field_2[0x12];
    Location *locations;
};

// Where the code of a block is in one function: the function's own range, or the entry in the block's list.
// @ 0x100fecb0 forced 0,1,2,8,9,4,7,5,6,3
int LexicalBlockFindBinaryLocationByFunction(tagLOCBLK *block, tagSYMBOL *function, unsigned long *start, unsigned long *end)
{
    Location *l = block->locations;
    if (!l) {
        if (block->kind < 2) {
            *start = function->start;
            *end = function->end;
            return 1;
        }
        return 0;
    }
    for (; l; l = l->next)
        if (l->function == function) {
            *start = l->start;
            *end = l->end;
            return 1;
        }
    return 0;
}
