// build: ltcg
#include "lur.h"

enum SR_Action { SR_None = 0, SR_Byte, SR_Word, SR_Dword };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0xf];
    Tuple *definition;
    int field_1c;
    unsigned number;
};

extern const unsigned long RegAttrib[];

struct IntegerOperand {
    char pad_0[0x28];
    __int64 value;
};

static __forceinline __int64 IntegerValue(Tuple *t)
{
    return ((IntegerOperand *)t)->value;
}

// The body of src/lur/find.cpp: with it the link knows that the callee leaves edx alone, and keeps `vars` there.
__declspec(noinline) int LurFindVar(Tuple *t, Tuple **vars, int n)
{
    t = t->prev;
    for (int i = 0; i < n; ++i) {
        if (t == vars[i])
            return 1;
    }
    return 0;
}

// @ 0x1004ab70 forced 0,1,4,10,11,12,13,30,31,7,6,21,22,23,2,3,8,9,5,24,25,26,27,29,28,35,34/14,15,16,17,18,19,20,32,33; speed off; counts entry=1000 v@1=0:900,2:40,4:30,6:20,7:10 fill
int LurIsIvSrc(tagLOOP *, Tuple *instr, Tuple *src, Tuple **vars, int *count, SR_Action action)
{
    int width = 0;
    switch (action) {
    case SR_None: break;
    case SR_Byte: width = 8; break;
    case SR_Word: width = 16; break;
    case SR_Dword: width = 32; break;
    default: width = 64; break;
    }
    unsigned mask = 1 << src->kind;
    if (mask & 0x180) {
        // A constant in a reduced 0x510 instruction has to lie in [0, width).
        if (action != SR_None && instr->opcode == 0x510 &&
            (IntegerValue(src) < 0 || IntegerValue(src) >= width))
            return 0;
        return 1;
    }
    if (!(mask & 0x66))
        return 0;
    if (src->kind == KIND_REG && src->reg && src->reg->kind == 1 &&
        (RegAttrib[src->reg->number] & 4))
        return 0;

    Tuple *def = src->prev;
    if (!def)
        return 0;
    int n = *count;
    if (!LurFindVar(src, vars, n)) {
        if (n == 16)
            return 0;
        vars[n] = def;
        *count = n + 1;
    }
    return 1;
}
