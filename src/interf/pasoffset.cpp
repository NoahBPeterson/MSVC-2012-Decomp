// Offsets between two places of the PAS map table.
#include "internal.h"
#include "context.h"

struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};

// @ 0x101554d0 forced 0,1,8,2,3,4,6,7,5
int ItfPasInterferenceOffset(unsigned a, unsigned b, int before, int after, long *offset)
{
    unsigned base = tlsContext.tls_ec48;
    if (a < base)
        return 0;
    if (b < base)
        return 0;
    PasWord *table = ((PasWord *&)tlsContext.pasMap);
    unsigned sa = (a - base) * 2;
    unsigned sb = (b - base) * 2;
    if (table[sa].hi != table[sb].hi)
        return 0;
    int x = table[sa + 1].hi;
    int y = table[sb + 1].hi;
    *offset = x < y ? y - x - before + 1 : y - x + after - 1;
    return 2;

}
