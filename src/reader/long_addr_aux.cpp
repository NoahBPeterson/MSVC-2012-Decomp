#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
    char field_1c[0x1c];
    unsigned flags;
};
void RdrRemoveBaseComp(Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10147520 forced 0,1,3,4,5,13,16,6,9,11,12,10,2,7/8,14,15; frame align pad
void RdrCheckLongAddrAux(Tuple *t, int mark)
{
    if (t->flags & 1)
        t = t->dst;
    unsigned leaf = (1u << t->kind) & 0xffe;
    __assume(leaf <= 0xffe);
    if (!leaf)
        return;
    unsigned reg = (1u << (signed char)t->kind) & 6;
    __assume(reg <= 6);
    tagSYM *sym;
    if (reg && (sym = t->sym)->definition) {
        _ReadWriteBarrier(); // Reload the definition after testing it in memory.
        Tuple *def = sym->definition;
        if (def->opcode == 0x52c && (sym->flags & 1)) {
            RdrRemoveBaseComp(def);
            t->sym->flags &= ~1;
            mark = 1;
        }
        unsigned op = def->opcode;
        if (op == 0x514)
            RdrCheckLongAddrAux(def->src, mark);
        else if (op - 0x52c <= 1) {
            RdrCheckLongAddrAux(def->src, mark);
            RdrCheckLongAddrAux(def->src->next, mark);
        }
    } else if (mark && t->kind == 2)
        t->sym->flags |= 1;
}
