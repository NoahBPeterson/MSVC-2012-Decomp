// build: ltcg
// Sets the flag that says whether an object has to be destroyed when an exception is thrown.
#include "tuple.h"
#include "context.h"
struct Handler {
    char field_0[0x1c];
    Tuple *first;       // 0x1c
};
struct HandlerNode {
    Handler *handler;
};
struct HandlerList {
    char field_0[8];
    HandlerNode *head;  // 0x08
};
struct _eh_info {
    char field_0[0x34];
    HandlerList *handlers;  // 0x34
};
struct TryNest {
    TryNest *previous;
    Tuple *start;       // 0x04
};

extern TupleType g_103fa150;
extern TupleType g_103fa15c;

// The body is that of tuple.obj (src/tuple/search.cpp): the link has to see which registers it leaves alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// The innermost open try, read through a reference whose address is asserted. The assertion is always true and makes no
// code, but it keeps each read a value of its own: the original loads the pointer again after the test.
static __forceinline TryNest *CurrentTry()
{
    auto &nest = tlsContext.tryNest;
    __assume(&nest != 0);
    return nest;
}

// @ 0x101f9800 exact
Tuple *WvmEhSetDtorFlag(_eh_info *info, int set, void (*insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *flag = Tuple::FindNextInstr(info->handlers->head->handler->first)->src;
    Tuple *enclosing = 0;
    if (CurrentTry())
        enclosing = CurrentTry()->start;
    unsigned long opcode = set ? 0x5f9 : 0x5f8;
    Tuple *value = Tuple::MakeInstr(opcode, g_103fa150, insert, where);
    value->enclosingTry = enclosing;
    Tuple *store = Tuple::MakeUnaryNoDst(0x5ce, g_103fa15c, flag, Tuple::InsertAfter, value);
    store->enclosingTry = enclosing;
    return store->prev;
}
