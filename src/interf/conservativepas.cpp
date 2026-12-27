// Aggregate points-at indices are conservative if any member is flagged.
#include "context.h"
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct tagBV;
struct Aggregate {
    Aggregate *next;
    unsigned index;
    tagBV *members;
    int kind;
    unsigned char hasDirect : 1;
    unsigned char conservative : 1;
};
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];
unsigned long __fastcall SbvNext(tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);

// @ 0x100d1d70 forced 0,1,2,3,4,8,9,10,11,12,17,5,6,7,15,16,19,20,18,13,14; counts entry=1000 fill; speed off; slot tv295 -8; slot _direct$1$3732 -4; reg t295#2 edx
void __fastcall ItfComputeConservativeAggregatePasIndices(tagBV *indirect)
{
    for (Aggregate *p = tlsContext.aggregates; p; p = p->next) {
        int direct = 0;
        int conservative = 0;
        if (SbvTestBit(tlsContext.tls_ec84, p->index))
            conservative = 1;
        for (unsigned i = SbvNext(p->members); i != ~0u; i = SbvNext(0)) {
            if (i < tlsContext.tls_ec68 || (i >= tlsContext.firstIndirect && !SbvTestBit(indirect, i)))
                direct = 1;
            if (SbvTestBit(tlsContext.tls_ec84, i)) {
                unsigned bit = p->index;
                conservative = 1;
                tagSBV *node = SbvGetOrAddNode(tlsContext.tls_ec84, bit);
                bit &= 63;
                node->low |= (unsigned)BIT_masks[bit];
                node->high |= g_100013b4[bit * 2];
            }
            if (direct && conservative)
                break;
        }
        p->hasDirect = direct;
        p->conservative = conservative;
    }
}
