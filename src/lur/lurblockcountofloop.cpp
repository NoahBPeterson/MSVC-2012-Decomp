// Counts the blocks that belong to a loop, plus those of its inner loops, times the copies each inner loop gets.
#include "block.h"
struct tagLOOP;
struct UnrollInfo {
    char field_0[0x10];
    int factor;
    int remainder;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    char field_8[0xc];
    tagBLOCK *first;
    tagBLOCK *last;
    char field_1c[0x24];
    UnrollInfo *unroll;
};
// @ 0x101a03b0 forced 0,4,1,2,3,5,11,12,6,7,8,10,9
int LurBlockCountOfLoop(tagLOOP *loop)
{
    int count = 0;
    tagBLOCK *block = loop->first;
    tagBLOCK *end = loop->last->next;
    for (; block != end; block = block->next)
        if (block->loop == loop)
            count++;
    for (tagLOOP *child = loop->inner; child; child = child->next) {
        int blocks = LurBlockCountOfLoop(child);
        UnrollInfo *unroll = child->unroll;
        int factor = 0;
        int remainder = 0;
        if (unroll) {
            factor = unroll->factor;
            remainder = unroll->remainder;
        }
        if (factor > 0)
            count += (factor + remainder) * blocks;
        else
            count += blocks;
    }
    return count;
}
