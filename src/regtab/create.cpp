// build: ltcg /Ob1 /Ot /EHs-c-
#include <new>
#include <string.h>
#include "symbol.h"

enum tagMEMPOOL { RegisterPool = 0 };
char *getmem(unsigned, unsigned);
__forceinline void *__cdecl operator new[](unsigned size, tagMEMPOOL pool)
{
    return getmem(pool, size);
}

template<int Pool, class T> T *AllocateArray(unsigned count)
{
    return new ((tagMEMPOOL)Pool) T[count];
}
// @ 0x10093cb0 forced frame align pad; counts entry=1 fill
template tagSYM *AllocateArray<0, tagSYM>(unsigned);

enum { RegisterCount = 364 };
extern tagSYM g_103ea530[RegisterCount];

// @ 0x10093c30 exact
tagSYM *RegCreateRegTable()
{
    tagSYM *table = AllocateArray<RegisterPool, tagSYM>(RegisterCount);
    memcpy(table, g_103ea530, sizeof(g_103ea530));
    for (unsigned i = 0; i < RegisterCount; ++i) {
        tagSYM *base = table[i].base;
        tagSYM *next = table[i].nextEquiv;
        if (base)
            table[i].base = table + (base - g_103ea530);
        if (next)
            table[i].nextEquiv = table + (next - g_103ea530);
    }
    return table;
}
