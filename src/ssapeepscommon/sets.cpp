#include "ssa.h"
#include "context.h"

// @ 0x1013f790 forced 0,1,2,5,6,7,9,10,3,4,8; reg t ecx
Tuple *CleanSsaSearchSetForIntConst(unsigned set)
{
    while (set) {
        for (Tuple *t = tlsContext.members[set]; t; t = t->next)
            if ((volatile unsigned char &)t->kind == 7)
                return t;
        set = tlsContext.parentSet[set];
    }
    return 0;
}

// @ 0x101a2920 forced 0,2,1; reg b edi; reg id edx
void CleanSsaAddToSet(unsigned a, unsigned b, Tuple *t)
{
    unsigned id = tlsContext.setOf[a];
    if (!id) {
        id = ((unsigned &)tlsContext.nextId)++;
        tlsContext.setOf[a] = id;
    }
    tlsContext.setOf[b] = id;
    (void)t;
}
