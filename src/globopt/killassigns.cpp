// Kill assignments whose live ranges overlap the given symbol, in its scope tree.
#include "context.h"
struct tagBV;
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

struct tagSYM {
    char pad_0[0xc];
    tagSYM *field_c;                        // 0xc
    tagSYM *field_10;                       // 0x10
    char pad_14[0x10];
    int field_24;                           // 0x24
    int field_28;                           // 0x28
    char pad_2c[0x20];
    tagBV *field_4c;                        // 0x4c
};

// @ 0x101a6420 forced 0,1,2,3,10,4/5,6,7,8,9; frame align on
void __fastcall GoptKillAssigns(tagSYM *sym, tagSYM *arg)
{
    tagBV *bv = sym->field_4c;
    if (bv) {
        SbvMinus(tlsContext.available, bv);
        if (tlsContext.killed)
            SbvOr(tlsContext.killed, bv);
    }
    tagSYM *child = sym->field_c;
    if (child == arg)
        return;
    for (tagSYM *s = child; s; s = s->field_10) {
        if (s == sym)
            continue;
        if (s->field_28 >= sym->field_24 + sym->field_28)
            continue;
        if (sym->field_28 >= s->field_24 + s->field_28)
            continue;
        GoptKillAssigns(s, child);
    }
}
