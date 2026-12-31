// build: /Zc:wchar_t-
// Returns the PAS index of the n-th source operand of kind 0x0b on a tuple.
#include "tuple.h"

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

// @ 0x1014ecb0 forced 0,1,3,4,5,2,6,8/7; reg _s$1 ecx; reg _count$1 esi
unsigned int __fastcall MscGetSrcNPasIndex(Tuple *t, int target)
{
    int count = 0;
    for (Tuple *s = t->srcs; s; s = s->next) {
        if (s->kind == 0x0b) {
            if (++count == target)
                return s->address;
        }
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1c8b);
}
