// build: /Zc:wchar_t-
// Vectoriser predicates on strides and statement forms.
#include "tuple.h"

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// @ 0x10164690 forced 0,2,3,4,5/1
bool __fastcall VNF_IsStrideNegative(Tuple *t)
{
    if (t->kind != 7)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\vect_vnf.cpp", 0x4d9);
    if (((t->type.ShortSize()) * 8) == 0x20)
        return t->field_28 < 0;
    return Tuple::CmpIval(t, 0) < 0;
}
