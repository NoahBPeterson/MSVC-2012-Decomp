#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
Tuple *OptRebuildTuples(Tuple *);

static __forceinline bool HasDefinition(Tuple *p)
{
    return p && ((1u << p->kind) & 6) && p->sym->def;
}

// @ 0x1018d860 forced 0,1,3,4,5,6,10,14,15,16,17,18,21,2~,19,20,7,8,9,11,12,13; frame align pad
Tuple *OptRebuildSrc(Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned leaf = (1u << kind) & 0xffe;
    __assume(leaf <= 0xffe);
    if (leaf) {
        t->operandFlags &= ~0x40;
        // Signed promotion keeps the second kind shift distinct.
        unsigned mask = 1u << (signed char)kind;
        if ((mask & 6) && t->sym->def)
            OptRebuildTuples(t->sym->def);
        else if ((mask & 0x60) && (HasDefinition(t->src) || HasDefinition(t->dst))) {
            if (HasDefinition(t->dst))
                OptRebuildTuples(t->dst->sym->def);
            if (HasDefinition(t->src))
                OptRebuildTuples(t->src->sym->def);
        }
    } else {
        t = OptRebuildTuples(t);
        if (t->flags & TUPLE_IS_INSTR)
            t = t->dst;
    }
    return t;
}
