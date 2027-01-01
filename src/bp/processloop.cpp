#include "loop.h"
struct tagBLOCK;
struct tagFUNC;
void BpMarkReachedFrom(tagFUNC *func, tagBLOCK *block);
void propagate_freq(tagBLOCK *block, tagBLOCK *head);

// Computes the block frequencies of a list of loops, the inner ones first.
// @ 0x10083490 forced 0,4,5,1,3,2
void BpProcessLoop(tagFUNC *func, tagLOOP *loop)
{
    for (; loop; loop = loop->next) {
        if (loop->children)
            BpProcessLoop(func, loop->children);
        BpMarkReachedFrom(func, loop->head);
        propagate_freq(loop->head, loop->head);
    }
}
