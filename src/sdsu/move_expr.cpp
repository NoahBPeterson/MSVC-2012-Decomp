// build: ltcg /O2
#include "tuple.h"
struct tagSYM { char field_0[0x18]; Tuple *definition; };
void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
static __forceinline void InsertBefore(Tuple *t, Tuple *where)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline bool HasDef(Tuple *p, tagSYM *&sym)
{
    unsigned mask = (1u << p->kind) & 6;
    __assume(mask <= 6);
    return mask && (sym = p->sym)->definition;
}

// Reload the definition after the operand flag test in each pass.
// @ 0x100b7440 forced 0,1,2,3,5,6,7,8,9,10,11,12,13,14,15,16,4; frame align pad; inline ?Unlink@Tuple@@SIXPAV1@@Z#1 no; inline ?Unlink@Tuple@@SIXPAV1@@Z#2 yes
Tuple *SduMoveExpr(Tuple *instr)
{
    Tuple *first = instr;
    tagSYM *sym;
    for (Tuple *p = instr->src; p; p = p->next) {
        if (HasDef(p, sym) && (p->operandFlags & 0x80)) {
            _ReadWriteBarrier();
            Tuple *def = sym->definition;
            Tuple::Unlink(def);
            InsertBefore(def, first);
            first = SduMoveExpr(def);
        }
    }
    for (Tuple *p = instr->src; p; p = p->next) {
        if (HasDef(p, sym) && !(p->operandFlags & 0x80)) {
            _ReadWriteBarrier();
            Tuple *def = sym->definition;
            Tuple::Unlink(def);
            InsertBefore(def, first);
            first = SduMoveExpr(def);
        }
    }
    return first;
}
