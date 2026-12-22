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

// @ 0x1008a3a0 open 94% regalloc: profiled build keeps t in esi and value in edi and moves the NoCodeGenPass kind checks to a cold area; the plain build swaps esi/edi, inlines those checks and keeps a zero register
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
        if (g_103e78cc) {
            if (kind == 1) {
            } else if (kind == 2) {
                if ((((DemandSym *)t->sym)->flags_44 & 4) == 0) {
                    *value = -1;
                    *isConst = 0;
                    return 0;
                }
            } else {
                *value = -1;
                *isConst = 0;
                return 0;
            }
        } else if (kind == 1) {
        } else if (kind == 2) {
            DemandSym *sym = (DemandSym *)t->sym;
            if (((DemandInner *)sym->field_c)->field_10 != 0) {
                *value = -1;
                *isConst = 0;
                return 0;
            }
            unsigned char op = sym->op;
            if (op == 4) {
                if ((sym->flags_9 & 2) != 0 && (sym->flags_a & 0x80) != 0) {
                    *value = -1;
                    *isConst = 0;
                    return 0;
                }
            } else if (op == 5 || op == 3 || op == 6) {
                if ((sym->flags_9 & 2) != 0 && (sym->flags_a & 0x80) != 0) {
                    *value = -1;
                    *isConst = 0;
                    return 0;
                }
            } else {
                *value = -1;
                *isConst = 0;
                return 0;
            }
        } else {
            *value = -1;
            *isConst = 0;
            return 0;
        }
        Tuple *prev = t->prev;
        if (!prev || (prev->field_14 & 3) != 2) {
            *value = -1;
            *isConst = 0;
            return 0;
        }
        Tuple *def = prev->prev;
        switch (def->opcode) {
        case 0x510:
            t = def->src;
            continue;
        case 0x514:
            t = def->src;
            if (((1 << t->type.BaseType()) & 0x1e) == 0) {
                *value = -1;
                *isConst = 0;
                return 0;
            }
            if ((unsigned short)(t->type.bits & 0xfff) < (unsigned short)(prev->type.bits & 0xfff))
                continue;
            break;
        }
        *value = -1;
        *isConst = 0;
        return 0;
    }
}
