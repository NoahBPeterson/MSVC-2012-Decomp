// interf.obj: update the PAS index recorded on a tuple.
#include "internal.h"

struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};
struct PasState {
    PasWord *table;                                     // the map table
    char pad_4[0x28];
    unsigned first;                                     // the pas number it starts at
};
extern __declspec(thread) PasState tls_ec1c;

unsigned ItfNewPAS(unsigned pas, long delta, unsigned baseType);

static __forceinline unsigned short baseTypeAndSize(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// Express the operand's place through `pas`, at the distance between the two in the map table.
// @ 0x10172440 exact
void ItfUpdatePasIndex(Tuple *t, unsigned pas)
{
    if (pas >= tls_ec1c.first) {
        PasState &state = tls_ec1c;             // c2 does not share the test's read of `first` with reads through it
        unsigned index = t->field_28;
        t->field_28 = ItfNewPAS(pas, state.table[(index - state.first) * 2 + 1].hi
                                         - state.table[(pas - state.first) * 2 + 1].hi,
                                baseTypeAndSize(t));
    }
}
