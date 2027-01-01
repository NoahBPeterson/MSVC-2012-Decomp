// Propagating function flags from one function record to another.
// build: ltcg
#include "fleet/tuple_s012.h"
#include "accessors.h"
#include "func.h"

template<class T> static __forceinline auto Read_flags_e4(T *p) -> decltype(p->flags_e4_int)
{
    __assume(p != 0);
    return p->flags_e4_int;
}

struct tagFUNCINNER {
    char pad_0[0x20];
    int field_20;
};

// The same body as src/fpmodel/propagateflags.cpp, which has the marker. The link sees here that it leaves edx alone, so
// PropagateFlags keeps `src` there across the call.
__declspec(noinline) void __fastcall FPMPropagateFlags(tagFUNC *to, tagFUNC *from)
{
    if (!(from->flags_e4_int & 0x80))
        return;
    to->fpmodel |= from->fpmodel & 0x1000;
    to->fpmodel |= from->fpmodel & 0x10000;
    to->fpmodel |= from->fpmodel & 4;
    to->fpmodel |= from->fpmodel & 0x80;
    to->flags_e4_int |= 0x80;
}

// @ 0x100ba640 forced 0,1,2,7,9,8,3,6/4,5
void __fastcall PropagateFlags(tagFUNC *dst, tagFUNC *src)
{
    dst->flags_e4_int |= Read_flags_e4(src) & 0x40;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x80;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x100;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x800;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x1000;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x200000;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x1000000;
    dst->flags_e4_int |= Read_flags_e4(src) & 0x8000;
    dst->flags_e8_int |= src->flags_e8_int & 0x20000;
    FPMPropagateFlags(dst, src);
    dst->flags_e8_int |= src->flags_e8_int & 0x10;
    dst->flags_e8_int |= src->flags_e8_int & 0x20;
    dst->flags_e8_int |= src->flags_e8_int & 8;
    dst->flags_e4_int |= Read_flags_e4(src) & 8;
    if (!dst->cookie)
        dst->cookie = src->cookie;
    if (Read_flags_e4(src) & 2) {
        if ((((tagFUNCINNER *)dst->symbol)->field_20 & 0x10000000) && !(((tagFUNCINNER *)src->symbol)->field_20 & 0x10000000))
            ((tagFUNCINNER *)dst->symbol)->field_20 &= ~0x10000000;
    }
    dst->flags_e4_int |= Read_flags_e4(src) & 2;
    if (!(Read_flags_e4(src) & 0x20))
        dst->flags_e4_int &= ~0x20;
    dst->flags_e8_int |= src->flags_e8_int & 0x2000000;
    dst->flags_e8_int |= src->flags_e8_int & 0x8000;
}
