#include "tuple.h"
class Tuple;
struct tagTUPSTACK {
    char field_0[0xc];
    unsigned short flags;
};
Tuple *RdrExtract(tagTUPSTACK *top, TupleType type, unsigned long offset, unsigned short bit, unsigned char count);
Tuple *RdrBitAccess(tagTUPSTACK *top, TupleType type);

// Takes a bit field out of the value on top of the stack.
// @ 0x101a3350 exact
Tuple *RdrBitExtract(tagTUPSTACK *top, TupleType type, unsigned short bit, unsigned char count)
{
    top->flags &= ~4;
    RdrExtract(top, type, 0, bit, count);
    return RdrBitAccess(top, type);
}
