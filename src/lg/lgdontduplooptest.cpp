// Tells whether the test of a loop must not be copied in front of it.
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagEDGE {
    tagEDGE *next;
    tagEDGE *next_in;
    int field_8;
    struct tagBLOCK *block;
};

int PogoAllowZeroTripTest(Tuple *);
// @ 0x100483b0 forced 0,3,11,12,4,6,8,10,14,15,16,5,13/1,2,7,9
int LgDontDupLoopTest(tagBLOCK *block)
{
    if (tlsContext.profileMode && ((int *)block->last->prev->reg)[4])
        return 1;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x12 && *(unsigned short *)((char *)t + 0x48) == 0xde)
            return 1;
        if (kind == 0x15 && t->opcode == 0x555)
            return 1;
        if (tlsContext.profileMode && !PogoAllowZeroTripTest(t))
            return 1;
    }
    return 0;
}
