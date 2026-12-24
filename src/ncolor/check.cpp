// Test the source operands of a tuple, as used by fixuplifetime.cpp.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;                                 // 0xc
    char pad_10[0x28];
    unsigned candidate;                           // 0x38
};

struct tagNCOLREGION;
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;                       // 0x8
    char pad_c[0x50];                             // 0x5c bytes per lifetime
};

extern __declspec(thread) Tuple **tls_f654;
extern __declspec(thread) tagNCOLLIFETIME *tls_f640;

// A register source without a physical register is uncolored if its home
// symbol's lifetime has no regions. The caller decides whether bit 0x80 counts.
// @ 0x100ca350 forced 0,7,8,1,6,10,11,2,3,4,5,9
int __fastcall NColCheckForUncolored(unsigned position, int includeFlagged)
{
    for (Tuple *src = tls_f654[position]->src; src; src = src->next) {
        if (src->kind != KIND_REG || src->reg)
            continue;
        if ((src->operandFlags & 0x80) && !includeFlagged)
            continue;
        unsigned index = src->sym->home->candidate;
        if (!tls_f640[index].regions)
            return 1;
    }
    return 0;
}
