// factor.obj: counting the uses of a tuple's factors.
#include "tuple.h"


void FactHashAdd(Tuple *t);

// Adds each factor of t to the hash; a factor whose opcode is c counts the factors of its own source instead, and
// one of opcode b recurses with 0x4f6 in place of b.
// @ 0x10189a50 forced 0,1,2,4,5,6,8,9,7,3; frame align pad
void FactUseCounts(Tuple *t, const unsigned long b, const unsigned long c)
{
    for (Tuple *e = t->src; e; e = e->next) {
        Tuple *f;
        if (e->opcode == c)
            f = e->src;
        else
            f = e;
        if (f->opcode != b) {
            FactHashAdd(f);
        } else {
            FactUseCounts(f, 0x4f6, c);
        }
    }
}
