// Rewriting of dead EH-pop state tuples.
#include "accessors.h"
#include "symbol.h"
#include "tuple.h"

CHECKED_READ(src)
CHECKED_READ(def)

struct _eh_info;
struct _eh_try_info {
    char field_0[0x10];
    int state;
    char field_14[0xc];
    void *firstCatch;
};

struct Clause {
    void *handler;
    struct Funclet {
        char field_0[0x14];
        int previousState;
        char field_18[0x1c];
        void *function;
    } *funclet;
    int state;
    int field_c;
    _eh_try_info *tryInfo;
};

Tuple *__fastcall EhgUpdateEhState(int state, int previous, _eh_info *info, Tuple *t);

// Nonzero for a register or symbol leaf. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Takes a state-popping tuple out of the list and hands its states to the enclosing scope.
static __forceinline void RemovePopState(Tuple *pop)
{
    int state = (int)(Read_src(pop)->kind == 7 ? Read_src(pop)->value : ((Clause *)pop->field_3c_ptr)->state);
    Clause *clause = (Clause *)pop->field_3c_ptr;
    EhgUpdateEhState((int)state, clause->funclet->previousState, (_eh_info *)clause->funclet, pop);
    Tuple::Remove(pop, 0);
}

// @ 0x101a29b0 forced 0,1,2,3,4,9,10/5,6,7,8; speed off; frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _next$1 first; reg _next$1 ebx; reg s320 edx
void __fastcall GoptRewriteDeadPopState(Tuple *t)
{
    if (!Read_src(t)->next)
        return;
    Tuple *next;
    for (Tuple *s = Read_src(t)->next; s; s = next) {
        next = s->next;
        if (LeafMask(s) && Read_def(s->sym) && Read_def(s->sym)->opcode == 0x57a) {
            Tuple *pop = Read_def(s->sym);
            __assume(pop != 0);
            RemovePopState(pop);
            Tuple::RemoveSrc(t, s);
        }
    }
}
