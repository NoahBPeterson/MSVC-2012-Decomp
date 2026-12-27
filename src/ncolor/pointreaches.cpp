// Does one tup reach another? Tups in the same block need the intra-block picture too.
#include "context.h"

int NColBlReachesBl(unsigned, unsigned);

// @ 0x100c9ff0 forced 0,1,2,3,5,4
int NColPointReachesPoint(unsigned from, unsigned to)
{
    unsigned b1 = tlsContext.blockOf[from];
    unsigned b2 = tlsContext.blockOf[to];
    if (b1 != b2)
        return NColBlReachesBl(b1, b2);
    // Equal or earlier positions in this block require a loop back edge.
    return from < to ? 1 : tlsContext.loopDepth[from] != 0;
}
