// Whether a kind of CSE kill touches a symbol, and the components of an aggregate PAS.
#include "context.h"

struct tagBV;
struct tagSYM {
    unsigned type;                                // bits 12..16: the base type
    char pad_4[7];
    unsigned char flags_b;                        // bit 5
};
struct Aggregate {
    Aggregate *next;
    unsigned pas;
    tagBV *components;
};

// @ 0x100e53d0 forced 0,1,3,5,6,4,2
int ItfCSETypeIsKilled(tagSYM *sym, unsigned kind)
{
    if ((sym->flags_b & 0x20) && kind == 2)
        return 0;
    if ((sym->type & 0x1f000) == 0x5000 && kind == 1)
        return 0;
    return 1;
}

// @ 0x101aa4a0 exact
tagBV *ItfGetAggregatePasIndexComponents(unsigned pas)
{
    for (Aggregate *a = tlsContext.aggregates; a; a = a->next)
        if (a->pas == pas)
            return a->components;
    return 0;
}
