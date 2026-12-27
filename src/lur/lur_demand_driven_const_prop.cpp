// Demand-driven constant propagation for a tuple (lur.obj).
#include "lur.h"

struct DemandSym {
    char pad_0[8];
    unsigned char op;                                  // 0x8
    unsigned char flags_9;                             // 0x9
    unsigned char flags_a;                             // 0xa
    char pad_b[1];
    void *field_c;                                     // 0xc
    char pad_10[0x34];
    unsigned char flags_44;                            // 0x44
};
struct DemandInner {
    char pad_0[0x10];
    int field_10;                                      // 0x10
};

Tuple *__fastcall LurMakeConstWithType(Tuple *t, TupleType type);

// No constant. The caller gets -1.
static __forceinline Tuple *NotConstant(__int64 *value, int *isConst)
{
    *value = -1;
    *isConst = 0;
    return 0;
}

// The same again: the original has two copies, and this one clears *isConst between the halves of *value.
static __forceinline Tuple *NotKnown(__int64 *value, int *isConst)
{
    struct Halves { int low, high; };
    ((Halves *)value)->low = -1;
    *isConst = 0;
    ((Halves *)value)->high = -1;
    return 0;
}

// The two state bits of a definition. The assertion keeps the mask an int, which the caller compares as a byte.
static __forceinline unsigned char DefState(Tuple *def)
{
    int state = def->field_14 & 3;
    __assume(state < 4);
    return (unsigned char)state;
}

// Whether t is a register or a symbol that only the statements seen here change.
static __forceinline int IsPrivate(Tuple *t, unsigned char kind)
{
    if (NoCodeGenPass.value)
        return kind == 1 || kind == 2 && (((DemandSym *)t->sym)->flags_44 & 4);
    if (kind == 1)
        return 1;
    if (kind != 2)
        return 0;
    DemandSym *sym = (DemandSym *)t->sym;
    if (((DemandInner *)sym->field_c)->field_10 != 0)
        return 0;
    unsigned char op = sym->op;
    if (op != 4 && op != 5 && op != 3 && op != 6)
        return 0;
    return (sym->flags_9 & 2) == 0 || (sym->flags_a & 0x80) == 0;
}

// @ 0x1008a3a0 forced 0,21,23,24,1,6,7,8,9,13,15,16,17,18,27,26,29,22,10,11,12,25,19,20~,14~,28/2,3,4,5; reg _t$1 esi; reg _value$1 edi; recalc k0 on
Tuple *__fastcall LurDemandDrivenConstProp(Tuple *t, __int64 *value, int *isConst)
{
    TupleType type = t->type;
    for (;;) {
        unsigned char kind = t->kind;
        if (kind == 7) {
            *value = *(__int64 *)&t->field_28;
            *isConst = 1;
            return LurMakeConstWithType(t, type);
        }
        if (!IsPrivate(t, kind))
            return NotKnown(value, isConst);
        Tuple *prev = t->prev;
        if (!prev || DefState(prev) != 2)
            return NotKnown(value, isConst);
        Tuple *def = prev->prev;
        switch (def->opcode) {
        case 0x510:
            t = def->src;
            continue;
        case 0x514:
            t = def->src;
            if (((1 << t->type.BaseType()) & 0x1e) == 0) {
                break;
            }
            if ((unsigned short)(t->type.bits & 0xfff) < (unsigned short)(prev->type.bits & 0xfff))
                continue;
            break;
        }
        return NotConstant(value, isConst);
    }
}
