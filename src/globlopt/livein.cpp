// Tests on a tuple's loop membership and on whether an induction variable can be widened.
#include "block.h"
#include "context.h"

struct tagBV;

// The part of a tuple these functions read. In globlopt's view the block pointer is at +0x24.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned type;                  // the low 12 bits hold the operand type
    int field_14;
    Tuple *prev;
    void *field_1c;
    unsigned short line;
    unsigned short field_22;
    tagBLOCK *block;                // 0x24
};

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x1019dc20 exact
unsigned char LoptIsLoopLiveIn(Tuple *t)
{
    if (((1 << t->kind) & 6) != 0)
        return SbvTestBit(tlsContext.tls_de18, (unsigned long)t->block->last);
    return 0;
}

// @ 0x1015d880 exact
unsigned char LoptCanWidenInductionVariable(Tuple *t)
{
    tagBLOCK *block = t->block;
    if ((*(unsigned short *)&t->type & 0xfff) >= block->generated)
        return SbvTestBit(tlsContext.tls_dda4, (unsigned long)block->last) != 0;
    return 0;
}
