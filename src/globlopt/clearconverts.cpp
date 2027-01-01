// Clearing the hoistable flag on convert tuples in a loop's scratch chains.
#include "tuple.h"
#include "loop.h"

struct ConvNode {
    ConvNode *next;                                // 0
    char pad_4[0x18];
    Tuple *chain;                                  // 0x1c
    Tuple *end;                                    // 0x20
};

// @ 0x10194e20 forced 0,5,6,7,1,4,2,3
void __fastcall LoptClearHoistableConverts(tagLOOP *loop)
{
    ConvNode *node = (ConvNode *)loop->first;
    while (node != *(ConvNode **)loop->end) {
        Tuple *t = node->chain;
        while ((t = t->next) != node->end) {
            if (t->opcode == 0x514)
                t->flags &= ~4;
        }
        node = node->next;
    }
}
