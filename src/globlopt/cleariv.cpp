// Clear the induction-variable bits of a tuple's destination symbol list.
#include "globopt.h"
#include "context.h"

struct tagBV;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvClrBit(tagBV *bv, unsigned long bit);

// @ 0x101116b0 forced 0,2,3,4,5,6,1
int LoptClearInductionVariable(Tuple *t)
{
    tagSYM *sym = (tagSYM *)((Tuple *)t->dst)->sym;
    if (SbvTestBit(tlsContext.testSet, sym->flags_20))
        return 0;
    for (sym = (tagSYM *)sym->base_p; sym; sym = (tagSYM *)sym->field_10)
        SbvClrBit(tlsContext.tls_dd8c, sym->flags_20);
    return 1;
}
