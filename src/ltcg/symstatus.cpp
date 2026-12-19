// Symbol kind and group queries used by the whole-program link's symbol table.
// build: ltcg

struct tagSCOPE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0xc];
    tagSCOPE *field_c;        // 0x0c
    char pad_10[0x10];        // 0x10..0x1f
    union {
        unsigned char field_20;   // 0x20, byte flags
        unsigned field_20dword;   // the same dword, bit 0x20000000
    };
    char pad_24[0x10];        // 0x24..0x33
    unsigned char field_34;   // 0x34, the SSR kind byte
    char pad_35[6];           // 0x35..0x3a
    unsigned field_3b;        // 0x3b, group bits 5..8
};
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
// @ 0x101174a0 open 84% type: the original also computes sym->field_34 - 1 into eax and drops it when the out2
// pointer is loaded; no source spelling kept that dead computation (a dead local, (void) casts and a second
// overwritten store all fold it away). The rest matches, including the call with out1 kept in edx
void __fastcall LtcgGetSymType(tagSYMBOL *sym, int *out1, int *out2)
{
    *out1 = SsrGetKind(sym);
    *out2 = (sym->field_3b >> 5) & 0xf;
}
