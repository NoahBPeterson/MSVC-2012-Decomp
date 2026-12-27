// Sink each store past its insertion point only if both halves of the range
// are free of intervening uses and definitions of the destination.
#include "fleet/tuple_s003.h"
#include "context.h"

struct TupleRefs {
    TupleRefs *next;                          // 0
    Tuple *tuple;                               // 4
    Tuple *where;                               // 8
    Tuple *first;                               // 0xc
    Tuple *end;                                 // 0x10
};

Tuple *__fastcall ItfUseOrDefInRange(Tuple *first, Tuple *end, Tuple *probe);

// @ 0x1019dc60 forced 0,7,1,2,5,6,3,4
void __fastcall NColSinkStores()
{
    // Access the store list through the thread state. Keep its address in its own register.
    CContext *state = &tlsContext;
    __assume(state != 0);
    for (TupleRefs *d = state->sinkList; d; d = d->next) {
        Tuple *t = d->tuple;
        if (ItfUseOrDefInRange(d->first, t->prev, t->dst))
            continue;
        if (ItfUseOrDefInRange(t->next, d->end, t->dst))
            continue;
        Tuple::Unlink(t);
        Tuple::InsertAfter(d->where, t);
    }
}
