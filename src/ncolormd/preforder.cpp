// build: /O2
// The order in which the general registers are tried for one symbol.
#include "tuple.h"
#include "context.h"

// One 64-bit piece of a sparse bit vector; the pieces stand in order of firstBit.
#pragma pack(push, 4)
struct SbvChunk {
    unsigned long firstBit;                         // 0x0
    unsigned __int64 bits;                          // 0x4
    SbvChunk *next;                                 // 0xc
};
#pragma pack(pop)

struct tagBV {
    SbvChunk *chunks;                               // 0x0
};

struct tagSYM {
    TupleType type;                                 // 0x0
    char field_4[0x40];
    tagBV *antiPreferred;                           // 0x44: the registers to try last
};

// One register of the function's register table.
struct RegTableEntry {
    char field_0[9];
    unsigned char used;                             // 0x9: 0x10 once the function uses the register
    char field_a[0x64 - 0xa];
};

extern const unsigned __int64 BIT_masks[];
extern const unsigned long RegAttrib[];             // bit 0: the callee has to save the register

// rax, rcx, rdx, rbx, rdi, rsi, rbp
extern const unsigned long g_10002704[7];
// r8, r9, r10, r11, r14, r15, r12, r13
extern const unsigned long g_1000553c[8];

static __forceinline SbvChunk *FindChunk(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63;
    for (SbvChunk *chunk = bv->chunks; chunk; chunk = chunk->next) {
        if (chunk->firstBit < first)
            continue;
        if (chunk->firstBit == first)
            return chunk;
        break;
    }
    return 0;
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    SbvChunk *chunk = FindChunk(bv, bit);
    return chunk && (chunk->bits & BIT_masks[bit & 63]) != 0;
}

// @ 0x1009e500 forced 0,1,2,3,18,4,5,7,8,9,72,21,22,23,24,25,75,26,27,36,28,29,30,31,32,67,33,34,35,6,10,11,60,70,71~,53,54,55,65,66,12,13,16,17~,56,57,73,74~,19,20,37,38,39,46,49,50,40,41,42,43,44,45,76,77,85,86,80,78,79,81,82,51,52,63,64,83,84/14,15,61,62,58,59,68,69,47,48; counts entry=1000 fill switch@L9=3:6,1:2,0:2,7:0 L6#1=2/8 L19#1=1/7 L21#1=8/2 L26#1=9/1 L28#1=3/7 L30#1=4/6 L33#1=1/7 L35#1=99/1 L37#2=8/2 L40#1=1/8 L42#1=99/1 L42#2=99/1 L48#1=9/1 L49#1=1/9 L51#1=1/9 L54#1=99/1 L56#1=1/9; reg _size$1 ecx; reg t1057 edi; prio t1052 last; reg t1052#2 eax
unsigned long *NColMdGetPrefRegOrder(tagSYM *sym)
{
    unsigned long *order = tlsContext.tls_119c4;
    unsigned long subreg;
    unsigned size = (unsigned short)sym->type.bits & 0xfff;
    // The original's profile tests the commonest size in front of the jump table, which still has an entry for it.
    if (size == 8) {
        subreg = 0;
    } else {
        switch (size) {
        case 1: subreg = 0x30; break;
        case 2: subreg = 0x20; break;
        case 4: subreg = 0x10; break;
        case 8: subreg = 0; break;
        default: __assume(0);
        }
    }

    unsigned n = 0;
    for (int i = 0; i < 7; ++i) {
        unsigned long reg = g_10002704[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if (!(RegAttrib[reg] & 1) || (((RegTableEntry *&)tlsContext.registers)[reg].used & 0x10))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 8; ++i) {
        unsigned long reg = g_1000553c[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if (!(RegAttrib[reg] & 1))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 7; ++i) {
        unsigned long reg = g_10002704[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if ((RegAttrib[reg] & 1) && !(((RegTableEntry *&)tlsContext.registers)[reg].used & 0x10))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 8; ++i) {
        unsigned long reg = g_1000553c[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if (RegAttrib[reg] & 1)
            order[n++] = subreg + reg;
    }
    // Last the registers left out above. Both loops test the vector again, as the original does.
    if (sym->antiPreferred) {
        for (int i = 0; i < 7; ++i) {
            unsigned long reg = g_10002704[i];
            if (!sym->antiPreferred || TestBit(sym->antiPreferred, reg))
                order[n++] = subreg + reg;
        }
        for (int i = 0; i < 8; ++i) {
            unsigned long reg = g_1000553c[i];
            if (!sym->antiPreferred || TestBit(sym->antiPreferred, reg))
                order[n++] = subreg + reg;
        }
    }
    order[15] = 0;
    return order;
}
