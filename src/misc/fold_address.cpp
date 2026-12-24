#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
static __forceinline bool HasDef(tagSYM *s) { __assume(s != 0); return s->def != 0; }

// @ 0x101a7440 forced 0,1,3,10,11,12,13,17,18,19,20,23,25,26,28,29,4,5,7,8,9,2,14,15,22,21,6,16,24,27; corder _multiply$1 < _unary$1; reg _constant$1 ebx
int MscFoldConstantAddress(Tuple *t, bool *constant)
{
    bool unary = false, multiply = false;
    unsigned op = t->opcode;
    if (op != 3) {
        if (op <= 0xf3) {
            *constant = false;
            return 0;
        }
        if (op == 0x52e || op <= 0xf5)
            multiply = true;
        else if (op == 0x13b)
            unary = true;
        else if (op == 0x163)
            multiply = true;
        else if (op != 0x52c) {
            *constant = false;
            return 0;
        }
    }
    int values[2];
    Tuple *p = t->src;
    if (p) {
        int *out = values;
        do {
            unsigned mask = (1u << p->kind) & 6;
            __assume(mask <= 6);
            int value;
            if (mask && HasDef(p->sym)) {
                value = MscFoldConstantAddress(p->sym->def, constant);
                if (!*constant)
                    return 0;
            } else if (p->kind == 7)
                value = p->field_28;
            else {
                *constant = false;
                return 0;
            }
            *out++ = value;
            p = p->next;
        } while (p);
    }
    if (unary)
        return values[0];
    if (multiply)
        return values[0] * values[1];
    return values[0] + values[1];
}
