#include "tuple.h"
struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a, flags_b;
    int field_c[3];
    Tuple *def;
};
unsigned char MarkDerefed(Tuple *, int *);
int MdTmpregIsColored(Tuple *);

static __forceinline bool HasDef(Tuple *p)
{
    return ((1u << p->kind) & 6) && p->sym->def;
}

// @ 0x100deb20 forced 0,1,2,4,5,6,9,10,11,12,13,14,15,3,7,8; speed on; prio visit first; reg visit ebx; reg t esi; reg result edi; reg p#1 eax
int SduWalkTree2(Tuple *t, unsigned char (*visit)(Tuple *, int *), int *result)
{
    if (visit == MarkDerefed) {
        for (Tuple *p = t->src; p; p = p->next)
            if (p->kind == 2)
                p->sym->flags_a |= 8;
        if (result)
            *result = 0;
    } else if (visit(t, result))
        return 1;
    for (Tuple *p = t->src, *next; p; p = next) {
        next = p->next;
        if (HasDef(p)) {
            // The recursive call reloads the definition after the null check.
            Tuple *volatile &def = p->sym->def;
            if (SduWalkTree2(def, visit, result))
                return 1;
        }
    }
    return 0;
}

// @ 0x1008cce0 forced 0,2,4,9,5,6,7,8,10,16,17,18,19,11,12,15,20,22,23,24,13,14,3,1,21
int cant_replicate(Tuple *operand)
{
    if (operand->kind == 6)
        operand = operand->src;
    Tuple *def = operand->sym->def;
    if (Tuple::QuerySideEffectHelper(def, 1))
        return 1;
    for (Tuple *p = def->dst; p; p = p->next)
        if (HasDef(p) && MdTmpregIsColored(p))
            return 1;
    for (Tuple *p = def->src; p; p = p->next) {
        if (HasDef(p)) {
            if (MdTmpregIsColored(p) || cant_replicate(p))
                return 1;
        } else if (p->kind == 2 && (p->sym->flags_b & 2))
            return 1;
    }
    return 0;
}
