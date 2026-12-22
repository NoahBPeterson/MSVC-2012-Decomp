#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// @ 0x101a7440 open 88% regalloc: after block order, swapping unary and multiply slots and forcing constant to ebx, the loop uses immediate zeros instead of keeping zero in edx and restoring it after recursion.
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
            if (mask && p->sym->def) {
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
