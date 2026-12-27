// Queries on the PAS index: value numbers, aggregate indices, indirect PAS flags.
#include "internal.h"
#include "context.h"

struct tagPAS { tagPAS *next; tagSYM *sym; };

struct PasMapEntry {                                    // one 16-byte entry of the map table
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
};

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x10172410 exact
unsigned __fastcall ItfGetValueNum(unsigned pas)
{
    if (pas >= tlsContext.tls_ec48)
        return ((PasMapEntry *&)tlsContext.pasMap)[pas - tlsContext.tls_ec48].field_4;
    return 0;
}

// @ 0x100d1b90 forced 0,1,3,4,2
int __fastcall ItfIsAggregatePasIndex(unsigned pas)
{
    if (tlsContext.tls_ecdc) {
        if (SbvTestBit(tlsContext.tls_ecdc, pas))
            return 1;
    }
    return 0;
}

// @ 0x100d4360 forced 0,2,1
tagPAS *__fastcall ItfGetPas(unsigned pas)
{
    // The original reads the limit twice: once into the compare, once into the subtraction.
    if (pas >= *(volatile unsigned *)&tlsContext.tls_ec48)
        pas = ((PasMapEntry *&)tlsContext.pasMap)[pas - tlsContext.tls_ec48].field_0;
    return tlsContext.pasLists[pas];
}

// @ 0x100e52c0 exact
unsigned char __fastcall ItfIndirPasIsFP(unsigned pas)
{
    if (pas >= *(volatile unsigned *)&tlsContext.tls_ec48)
        pas = ((PasMapEntry *&)tlsContext.pasMap)[pas - tlsContext.tls_ec48].field_0;
    return tlsContext.firstTable[pas] == 1;
}

// @ 0x100e5280 forced 0,2,1
unsigned char __fastcall ItfIndirPasIsPtr(unsigned pas)
{
    if (pas >= *(volatile unsigned *)&tlsContext.tls_ec48)
        pas = ((PasMapEntry *&)tlsContext.pasMap)[pas - tlsContext.tls_ec48].field_0;
    return ((const unsigned char *&)tlsContext.secondTable)[pas] == 1;
}
