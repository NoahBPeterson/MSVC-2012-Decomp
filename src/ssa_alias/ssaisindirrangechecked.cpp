// Whether a block that dominates this one in the same loop already checked the range of an indirection.
#include "context.h"
class Tuple;
struct tagBV;
struct tagBLOCK { tagBLOCK *next; tagBLOCK *prev; char field_8[0x10]; unsigned flags; char field_1c[0x80]; tagBV *dominators; char field_a0[0xc]; int loop; char field_b0[8]; unsigned number; };
unsigned char FbvTestBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
// @ 0x1017b860 forced 0,1,2,3,7,8,10,11,4,5,6,9; reg t201 eax; reg t200 eax
bool SsaIsIndirRangeChecked(Tuple *t, tagBLOCK *block, unsigned key, bool withStores)
{
    tagBLOCK *other = block;
    do {
        int loop = block->loop;
        __assume(loop != -1);
        if (other->flags & 0x10 || other->loop != loop)
            return false;
        unsigned number = other->number;
        if (FbvTestBit(block->dominators, number)
            && (SbvTestBit(tlsContext.tls_114c4[number], key) || withStores && SbvTestBit(tlsContext.tls_114c0[number], key)))
            return true;
        other = other->prev;
    } while (other);
    return false;
}
