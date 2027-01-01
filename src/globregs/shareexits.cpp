// Whether two loops of the global-register pass share an exit block.
#include "loop.h"

struct ExitBlock;

// @ 0x1016bbf0 forced 0,9,10,13,1,4,5,6,7,2,3,8,11,12
int LoopSharesExits(tagLOOP *loop)
{
    for (tagLOOP *l = loop->parent; l; l = l->parent) {
        for (tagBLOCKLIST *a = l->exits; a; a = a->next) {
            for (tagBLOCKLIST *b = loop->exits; b; b = b->next) {
                if (a->block == b->block)
                    return 1;
            }
        }
    }
    return 0;
}
