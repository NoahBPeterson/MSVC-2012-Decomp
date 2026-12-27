// interf.obj: update the PAS index recorded on a tuple.
#include "internal.h"
#include "context.h"

struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};

unsigned ItfNewPAS(unsigned pas, long delta, unsigned baseType);

static __forceinline unsigned short baseTypeAndSize(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// Express the operand's place through `pas`, at the distance between the two in the map table.
// @ 0x10172440 exact
void ItfUpdatePasIndex(Tuple *t, unsigned pas)
{
    if (pas >= tlsContext.tls_ec48) {
        CContext &state = tlsContext;             // c2 does not share the test's read of `first` with reads through it
        unsigned index = t->field_28;
        t->field_28 = ItfNewPAS(pas, ((PasWord *&)state.pasMap)[(index - state.tls_ec48) * 2 + 1].hi
                                         - ((PasWord *&)state.pasMap)[(pas - state.tls_ec48) * 2 + 1].hi,
                                baseTypeAndSize(t));
    }
}
