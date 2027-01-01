// Whether a block that dominates this one in the same loop already checked the range of an indirection.
#include "block.h"
#include "context.h"
class Tuple;
struct tagBV;
unsigned char FbvTestBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
// @ 0x1017b860 forced 0,1,2,3,7,8,10,11,4,5,6,9; reg t201 eax; reg t200 eax
bool SsaIsIndirRangeChecked(Tuple *t, tagBLOCK *block, unsigned key, bool withStores)
{
    tagBLOCK *other = block;
    do {
        int loop = block->loop_int;
        __assume(loop != -1);
        if (other->flags & 0x10 || other->loop_int != loop)
            return false;
        unsigned number = other->number_u;
        if (FbvTestBit(block->dominators, number)
            && (SbvTestBit(tlsContext.tls_114c4[number], key) || withStores && SbvTestBit(tlsContext.tls_114c0[number], key)))
            return true;
        other = other->prev;
    } while (other);
    return false;
}
