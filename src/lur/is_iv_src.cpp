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

int LurFindVar(Tuple *, Tuple **, int);

// @ 0x1004ab70 open 87% layout: action selection and signed 64-bit range checks are distributed differently across the hot and cold blocks
int LurIsIvSrc(tagLOOP *, Tuple *instr, Tuple *src, Tuple **vars, int *count, SR_Action action)
{
    int width;
    switch (action) {
    case SR_None: width = 0; break;
    case SR_Byte: width = 8; break;
    case SR_Word: width = 16; break;
    case SR_Dword: width = 32; break;
    default: width = 64; break;
    }
    unsigned mask = 1u << (src->kind & 31);
    if (mask & 0x180) {
        if (action != SR_None && instr->opcode == 0x510)
            return IntegerValue(src) >= 0 && IntegerValue(src) < width;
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
