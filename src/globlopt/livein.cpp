// Tests on a tuple's loop membership and on whether an induction variable can be widened.
#include "block.h"
#include "tuple.h"
#include "context.h"

struct tagBV;

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x1019dc20 exact
unsigned char LoptIsLoopLiveIn(Tuple *t)
{
    if (((1 << t->kind) & 6) != 0)
        return SbvTestBit(tlsContext.tls_de18, (unsigned long)((tagBLOCK *)t->sym)->last);
    return 0;
}

// @ 0x1015d880 exact
unsigned char LoptCanWidenInductionVariable(Tuple *t)
{
    tagBLOCK *block = (tagBLOCK *)t->sym;
    if ((*(unsigned short *)&t->type & 0xfff) >= block->generated)
        return SbvTestBit(tlsContext.tls_dda4, (unsigned long)block->last) != 0;
    return 0;
}
