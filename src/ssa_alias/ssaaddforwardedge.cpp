// Adds a definition with an empty use list and gives its number, growing the table when it is full.
#include "context.h"
class Tuple;
struct SsaUse {
    Tuple **link;
    Tuple *user;
};
struct SsaDefUses {
    int count;
    int capacity;
    SsaUse *uses;
};
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
// @ 0x1008f680 forced 0,4,1,3,2
unsigned SsaAddForwardEdge()
{
    if (tlsContext.lastDefinition + 2 == tlsContext.defCapacity) {
        unsigned capacity = tlsContext.defCapacity * 6 / 5;
        if (capacity < tlsContext.lastDefinition + 12)
            capacity = tlsContext.lastDefinition + 12;
        SsaDefUses *defs = (SsaDefUses *)getmem(0x1a, capacity * sizeof(SsaDefUses));
        memcpy(defs, tlsContext.uses, (tlsContext.lastDefinition + 2) * sizeof(SsaDefUses));
        tlsContext.defCapacity = capacity;
        tlsContext.uses = defs;
    }
    unsigned number = ++tlsContext.lastDefinition;
    tlsContext.uses[number].capacity = 2;
    tlsContext.uses[number].count = 0;
    tlsContext.uses[number].uses = (SsaUse *)getmem(0x1a, 2 * sizeof(SsaUse));
    return number;
}
