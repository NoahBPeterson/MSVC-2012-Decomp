// Symbol-table walk callback used when splitting the symbol table for outlining.
#include "fesymbol.h"
#include "fleet/tuple_s062.h"

#pragma pack(push, 1)
#pragma pack(pop)

struct tagOTHER {
    char field_0[0xc];
    unsigned char field_c;
};

struct tagSYMWALKDATA {
    tagSYMBOL **syms;
    tagOTHER *other;
};

// @ 0x101e02d0 exact
void __fastcall OtlSplitSymtabCallbackOld(tagSYMWALKDATA *d)
{
    tagSYMBOL *sym = *d->syms;
    if (sym->kind_8 == 1)
        return;
    tagSYMBOL *s2 = sym->segment;
    s2->field_39 = 1;
    tagOTHER *o = d->other;
    if (!o)
        return;
    if (o->field_c != 3)
        return;
    // Two adjacent byte stores combine into the original's mov word [s2+0x3b], 0x101.
    s2->field_3b_u8 = 1;
    s2->field_3c_u8 = 1;
}
