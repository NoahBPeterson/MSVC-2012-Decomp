// build: /Zc:wchar_t-
// Small helpers in the x64 code generator.
#include "fleet/tuple_s065.h"

#define TY(t) (*(unsigned short *)&(t)->type & 0xfff)

extern const long long Opcode_dope[];
extern const char *g_103f9880;
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// Whether `value` already is a sign-extended 8-bit value.
// @ 0x10250fb0 exact
int __fastcall sign_extend(long value)
{
    return (char)value == value;
}

// Whether an instruction needs a REX.W bit.
// @ 0x10250920 open 95% other: the type test loads the word and masks with 0xfff in eax (and cx, ax) where the original masks the memory operand (mov ecx, 0xfff; and cx, [mem])
int __fastcall RequiresWbit(Tuple *t)
{
    unsigned opcode = t->opcode;
    switch (opcode) {
    case 0x2fd: case 0x2ff: case 0x300: case 0x302: case 0x307: case 0x308:
    case 0x415: case 0x416: case 0x46b: case 0x46c: case 0x46d: case 0x46e:
        return 1;
    }
    long long dope = Opcode_dope[opcode];
    if (dope & 0x2000000000LL)
        return TY(t->src) == 8;
    return (dope & 0x4000000000LL) || (dope & 0x800000000LL);
}

// Whether a three-byte VEX prefix is needed for this instruction.
// @ 0x102509d0 forced reg dope#1 edi; reg dope#2 ecx
int __fastcall ThreeByteVexNeeded(Tuple *t, unsigned char x)
{
    if (x >= 0x10)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\code.c", 0xb7);
    long long dope = Opcode_dope[t->opcode];
    return (dope & 0x20000000) || (dope & 0x40000000) ||
        (dope & 0x100000000LL) || (x & 0xfb) || RequiresWbit(t);
}

struct tagSYMBOL;
struct DATABUF { void __thiscall FixX8664Offset(unsigned long, tagSYMBOL *); };
struct FixupState {
    unsigned long offset;
    short type;
    unsigned short kind;
    DATABUF *buf;
};
extern __declspec(thread) FixupState tls_115d4;
extern __declspec(thread) unsigned long tls_58f8;
extern __declspec(thread) unsigned long tls_115d0;

// Set up the relocation fixup state for the current instruction.
// @ 0x10250a40 exact
void __fastcall sub_10250a40(unsigned long off, tagSYMBOL *sym, unsigned short x, unsigned short)
{
    tls_115d4.offset = off;
    tls_115d4.type = x;
    tls_115d4.kind = 4;
    tls_115d4.buf->FixX8664Offset(off, sym);
    tls_115d0 = tls_58f8;
    tls_58f8 = 0;
}

// Emit the VEX/EVEX prefix bytes for an AVX instruction into `out`.
// @ 0x10250aa0 open other: the prefix-bit packing decision tree has not been reconstructed byte-exactly
int __fastcall sub_10250aa0(Tuple *t, char *out, unsigned char *p, int len)
{
    (void)t; (void)out; (void)p; (void)len;
    return 0;
}
