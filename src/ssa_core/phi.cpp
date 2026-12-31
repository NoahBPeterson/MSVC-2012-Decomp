#include "block.h"
#include "ssa.h"


struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};

// @ 0x1007b7e0 forced 0,1,7,2,3,4,5,8,9,10,6
void SsaClearPhiVisited(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (t->opcode == 0x529 || t->opcode == 0x52a)
                t->field_24 = 0;
            else if (t->kind != 0x1a)
                break;
}

// @ 0x1018a870 forced 0,3,5,6,1,2,4,8,7,9,10
bool SsaIsUselessAliasedPhi(Tuple *t)
{
    unsigned target = t->field_34->field_14 >> 2;
    Tuple *src = t->src;
    unsigned other = 0;
    for (;;) {
        if (!src)
            return true;
        unsigned d = src->prev->field_14 >> 2;
        if (d == target) {
            src = src->next;
            continue;
        }
        if (!other)
            other = d;
        else if (other != d)
            return false;
        src = src->next;
    }
}
