#include "tuple.h"
#include <string.h>
#pragma intrinsic(memcpy)
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    char field_9[0x23];
    Tuple *value;
};
struct ThreadState {
    char field_0[0xdd00];
    int fastCost;
};
extern __declspec(thread) ThreadState tls_8;
extern TupleType g_103fa628, g_103fa62c;
int sign_extend(long);

// @ 0x100561c0 forced 0,1,15/2,3,4,5,6,7,8,9,10,11,12,13,14
int CmdLoadCost(tagSYM *sym)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->fastCost)
        return sym->kind == 13 ? 1 : 2;
    unsigned char kind = sym->kind;
    if (kind == 13) {
        Tuple *value = sym->value;
        if (value->kind == 7) {
            // Integer constants span the adjacent low and high words.
            int words[] = { value->field_28, value->field_2c };
            __int64 bits;
            memcpy(&bits, words, sizeof(bits));
            if (!bits)
                return 2;
            return sign_extend(value->field_28) ? 3 : 5;
        }
        return 5;
    }
    if (kind == 3 || kind == 4 || kind == 5 || kind == 6)
        return 3;
    return 6;
}

// @ 0x10186800 forced 0,1,2,6,7,3,4,5
Tuple *CmdInsertExit(tagSYM *sym, tagSYM *reg, Tuple *where)
{
    TupleType type = sym->type.bits == g_103fa628.bits ? g_103fa62c : sym->type;
    unsigned char kind = sym->kind;
    unsigned long op = kind == 4 || kind == 5 || kind == 3 || kind == 6 ? 0x4fc : 0x4fd;
    return Tuple::MakeUnary(0x519, type, Tuple::MakeSym(op, type, sym),
                            Tuple::MakeReg(0x4fb, type, sym, reg), Tuple::InsertAfter, where);
}
