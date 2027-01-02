// Find a register of the requested width in the alias chain (gapsearch.cpp).
#include "symbol.h"

struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);


// @ 0x100c6680 forced 0,7,1,2,3,4,5,8,6
tagSYM *NColDesiredReg(tagSYM *reg, unsigned width, tagBV *bv)
{
    tagSYM *s = reg->aliases;
    while (s) {
        if (s->type.Size() == width &&
            (reg == s || (reg->offset < s->size + s->offset &&
                          s->offset < reg->size + reg->offset)) &&
            SbvTestBit(bv, s->regnum))
            break;
        s = s->nextAlias;
    }
    return s;
}
