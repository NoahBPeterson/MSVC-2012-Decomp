// LtcgGetNextCOFFSym and LtcgGetNextCOFFAuxSym (ltcg.obj): walk the symbol table of an object file, one record per call.
// They stand in a header because the enumerators of utccom.obj have them expanded in place, and both have to use the same
// static variables. ltcg/object_maps.cpp and ltcg/auxiliary.cpp hold the functions themselves.
#pragma once
#include "staticvalue.h"

void *CoffGetSym(unsigned *position, unsigned *index);
void *CoffGetNextAuxSym(unsigned long *position);

// explicitIndex is 0 for the next symbol. Otherwise index points at the symbol before the wanted one, or is 0 to start again.
__forceinline void *LtcgGetNextCOFFSym(int explicitIndex, unsigned long *index)
{
    static StaticValue<unsigned> g_10304034;                // where the walk stands
    if (explicitIndex) {
        if (!index) {
            g_10304034.value = 0;
            return 0;
        }
        unsigned next = *index + 1;
        return CoffGetSym(&next, (unsigned *)index);
    }
    return CoffGetSym(&g_10304034.value, (unsigned *)index);
}

// Where the auxiliary records of a symbol begin (auxiliary.cpp, which has it expanded in place too).
unsigned long FirstAuxSym(unsigned long index);

// ~0 for the next auxiliary record, anything else for the symbol whose records come next.
__forceinline void *LtcgGetNextCOFFAuxSym(unsigned long index)
{
    static StaticValue<unsigned long> g_103fa9cc;           // where the walk stands
    if (index == ~0ul)
        return CoffGetNextAuxSym(&g_103fa9cc.value);
    g_103fa9cc.value = FirstAuxSym(index);
    return 0;
}
