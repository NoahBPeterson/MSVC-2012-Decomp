#include "func.h"
#include "block.h"
#include "ssa.h"



// @ 0x1007b7e0 forced 0,1,7,2,3,4,5,8,9,10,6
void SsaClearPhiVisited(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks_block; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (t->opcode_u32 == 0x529 || t->opcode_u32 == 0x52a)
                t->field_24b = 0;
            else if (t->kind != 0x1a)
                break;
}

// @ 0x1018a870 forced 0,3,5,6,1,2,4,8,7,9,10
bool SsaIsUselessAliasedPhi(Tuple *t)
{
    unsigned target = t->dst->ssaBits >> 2;
    Tuple *src = t->src;
    unsigned other = 0;
    for (;;) {
        if (!src)
            return true;
        unsigned d = src->prev->ssaBits >> 2;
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
