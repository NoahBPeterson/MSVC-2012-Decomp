// build: /Zc:wchar_t-
#include "tuple.h"

void __fastcall assert(const unsigned short *file, int line);

// @ 0x10153c00 forced 0,1,2,3,5,7/4,6; reg * ecx
unsigned MscGetSrcPasIndex(Tuple *t)
{
    for (t = t->src; t; t = t->next) {
        if (t->kind == KIND_PAS)
            return t->field_24;
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1c72);
}

// The index of the memory-location set among an instruction's destinations.
// @ 0x10153c20 forced 0,3,1,5,7,2/4,6; reg * ecx
unsigned MscGetDstPasIndex(Tuple *t)
{
    for (t = t->dst; t; t = t->next) {
        if (t->kind == KIND_PAS)
            return t->field_24;
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1c63);
}
