// build: ltcg /Ob1
// Replaces an instruction by a call that takes over its operands, definitions and position.
// Whether the leaf's kind is one of the kinds in the mask.
#include "tuple.h"
#include "context.h"
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagSYM;
struct tagREGION;
struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
    char field_14[0xc];
    unsigned char flags;
};
struct tagSYM {
    char field_0[0xc];
    tagSYMBOL *base;
    char field_10[8];
    Tuple *def;
};
void SymSetSyDef(tagSYM *, Tuple *);
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
// @ 0x101517c0 forced 0,3,4,5,9,10,11,14,1,2,6,8,7/12,13; frame align pad; reg t299 ecx
Tuple *Tuple::ChangeToCall(Tuple *t, unsigned long op, Tuple *callee, unsigned char convention)
{
    Tuple *call = MakeCall(op, t->type, 0, callee, convention, 0, 0);
    CopyDebugTags(call, t);
    call->set_region(t->region);
    if (tlsContext.managed && (callee->symbol->flags & 0x40))
        call->field_3c = t->field_3c;
    call->src->next = t->src;
    call->dst = t->dst;
    t->src = 0;
    t->dst = 0;
    for (Tuple *d = call->dst; d; d = d->next) {
        if (In(d->kind, 6)) {
            tagSYM *sym = d->sym;
            if (sym->def) {
                if (sym->base->field_10)
                    SymSetSyDef(sym, call);
                else
                    sym->def = call;
            }
        }
    }
    if (tlsContext.profileMode && t->field_28) {
        call->field_28 = t->field_28;
        t->field_28 = 0;
    }
    InsertBefore(t, call);
    Unlink(t);
    Free(t);
    return call;
}
