// Expand the two sparse PAS type sets into byte tables.
#include "context.h"
#pragma pack(push, 4)
struct tagSBV {
    unsigned base;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
extern const unsigned __int64 BIT_masks[];
char *__fastcall getmem(unsigned pool, unsigned size);

void __fastcall SbvFree(tagBV *);

static __forceinline bool Find(tagBV *set, unsigned base, tagSBV **position)
{
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->base >= base) {
            *position = p;
            return p->base == base;
        }
    }
    *position = 0;
    return true;
}

static __forceinline bool Contains(tagBV *set, unsigned index)
{
    tagSBV *node;
    if (!Find(set, index & ~63u, &node) || !node)
        return false;
    unsigned bit = index & 63;
    return (BIT_masks[bit] & node->bits) != 0;
}

// @ 0x10052730 forced 0,1,2,3,4,18,5,6,8,22,9,10,11,26,12,24,20,21,27,25,15,16,17,7,28,14,23,13,19; counts entry=1000 fill; speed off
void __fastcall BuildPasTypeTables()
{
    ((unsigned char *&)tlsContext.firstTable) = (unsigned char *)getmem(0, tlsContext.tls_ec48);
    ((unsigned char *&)tlsContext.secondTable) = (unsigned char *)getmem(0, tlsContext.tls_ec48);
    for (unsigned i = 0; i < tlsContext.tls_ec48; ++i) {
        if (Contains(tlsContext.modeTwo, i))
            ((unsigned char *&)tlsContext.firstTable)[i] = 1;
        else if (Contains(tlsContext.modeOne, i))
            ((unsigned char *&)tlsContext.secondTable)[i] = 1;
    }
    SbvFree(tlsContext.modeTwo);
    SbvFree(tlsContext.modeOne);
}
