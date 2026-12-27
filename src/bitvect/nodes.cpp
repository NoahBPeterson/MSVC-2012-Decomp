// build: /O2
#include "storage.h"
#include "context.h"

// @ 0x100d6820 forced 0,1,5,2,3,4; reg t219 edi; reg _end ebx; reg _item edx; shrinkwrap off; reg t217 ecx; prio _node first
tagSBV *SbvAlloc(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}
