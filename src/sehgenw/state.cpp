// The current inlining state and enclosing try stack.
#include "tuple.h"
#include "context.h"
char *getmem(unsigned, unsigned);
class WvmTCStateRec {
public:
    int state;
    WvmTCStateRec *previous;
};

// @ 0x101f9ea0 forced 0,2,3,1
int __fastcall WvmTCState(void)
{
    WvmTCStateRec *p = tlsContext.tls_129a0;
    if (!p)
        return 0xffffffff;
    return p->state;
}

struct TryNest {
    TryNest *previous;
    Tuple *start;
};
struct CommonEHState {
    int field_0;
    int state;
};

// @ 0x10183030 exact
void WvmNewTryNest(Tuple *start)
{
    TryNest *nest = (TryNest *)getmem(8, sizeof(TryNest));
    nest->previous = tlsContext.tryNest;
    tlsContext.tryNest = nest;
    nest->start = start;
}

// @ 0x10182e80 exact
void WvmPushTCState(int state)
{
    WvmTCStateRec *entry = (WvmTCStateRec *)getmem(8, sizeof(WvmTCStateRec));
    entry->state = state;
    entry->previous = tlsContext.tls_129a0;
    tlsContext.tls_129a0 = entry;
}

struct StateChange {
    char field_0[8];
    int state;
};

// @ 0x10182e00 forced 0,1,2,3,5,8,9,10,11,6,7,4; reg state ebx; reg changed edi
int WvmEhgPropagateEhStateTup(Tuple *t, int state)
{
    int changed = 0;
    for (; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x581 || t->opcode == 0x57a)
            state = ((StateChange *)t->field_3c)->state;
        if (t->field_2c != state) {
            if (t->field_2c > state)
                break;
            t->field_2c = state;
            changed = 1;
        }
        if (!Tuple::HasFallThrough(t))
            break;
    }
    return changed;
}

// @ 0x10182e60 exact
void WvmPopTCState()
{
    tlsContext.tls_129a0 = tlsContext.tls_129a0->previous;
}

// @ 0x10182fa0 exact
void WvmPopTryNest()
{
    tlsContext.tryNest = tlsContext.tryNest->previous;
}

// @ 0x10183db0 exact
int ComEHState()
{
    return ((CommonEHState *&)tlsContext.tls_1298c) ? ((CommonEHState *)tlsContext.tls_1298c)->state : tlsContext.level;
}
