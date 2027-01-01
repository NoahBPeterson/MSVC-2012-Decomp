// Symbol kind and group queries used by the whole-program link's symbol table.
// build: ltcg
#include "fesymbol.h"

struct tagSCOPE;
#pragma pack(push, 1)
#pragma pack(pop)

enum tagSSR_TYPE { SSR_OTHER = 0 };

// Stand-in for the not yet matched SsrGetKind (0x10116a20). The whole-program link
// needs to see that it returns in eax and keeps ecx and edx: the caller holds the
// kind output pointer in edx across the call.
__declspec(noinline) tagSSR_TYPE __fastcall SsrGetKind(tagSYMBOL *sym)
{
    return (tagSSR_TYPE)sym->field_34;
}

// Kind and group of a symbol, for the exported-symbol checks.
// @ 0x101174a0 exact
// The switch on field_34 keeps the original's test of sym->field_34 - 1; both ways give the same group.
void __fastcall LtcgGetSymType(tagSYMBOL *sym, int *out1, int *out2)
{
    *out1 = SsrGetKind(sym);
    int group;
    switch (sym->field_34) {
    case 1:
        group = (sym->field_3b >> 5) & 0xf;
        break;
    default:
        group = (sym->field_3b & 0x1e0) >> 5;
        break;
    }
    *out2 = group;
}
