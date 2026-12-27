// build: /Zc:wchar_t-
// COMDAT attribute names. The case order matches the jump table in the
// original; case 2 is deliberately first.
#include "fleet/list_s050.h"

// @ 0x101ce560 exact
char *LiComdatAttrib(unsigned char kind)
{
    switch (kind) {
    case 2: return "any";
    case 1: return "noduplicate";
    case 3: return "samesize";
    case 4: return "exactmatch";
    case 5: return "associative";
    case 6: return "largest";
    case 7: return "newest";
    case 8: return "associative symbol";
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x3b1);
}
