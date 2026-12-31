// build: ltcg
// Closes an exception state at the instruction before a tuple by inserting the fault that ends its try.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
#include "accessors.h"
CHECKED_READ(line)
struct tagFUNC { char field_0[0x48]; int field_48; };
struct _eh_info {
    char field_0[0x10];
    unsigned flags;
    int field_14;
    int state;
    char field_1c[0x18];
    tagFUNC *func;
};
struct TRYNEST { TRYNEST *next; Tuple *tryTuple; };

_eh_info *get_ehinfo(int);
Tuple *WvmEhMakeFault(tagFUNC *, Tuple *);
int WvmTCState();
Tuple *WvmEhSetDtorFlag(_eh_info *, int, void (*)(Tuple *, Tuple *), Tuple *);
__declspec(noinline) void WvmPopTryNest()
{
    ((TRYNEST *&)tlsContext.tryNest) = ((TRYNEST *)tlsContext.tryNest)->next;
}

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
// @ 0x10182ef0 forced 0,1,2,3,4,5,8,9,10/6,7
int WvmEhCloseState(int state, Tuple *t)
{
    _eh_info *info = get_ehinfo(state);
    if (info->func && !(info->flags & 0x400)) {
        do
            t = Tuple::FindPrevLabelOrInstr(t);
        while (t->kind == 0x1a);
        State()->line = t->line;
        unsigned short line = t->line;
        if (line)
            tlsContext.sourceLine = line + tlsContext.func->field_48;
        if ((info->flags & 0x2000) && info->state < WvmTCState())
            WvmEhSetDtorFlag(info, 1, Tuple::InsertAfter, t);
        else {
            Tuple *tryTuple = ((TRYNEST *)tlsContext.tryNest)->tryTuple;
            WvmPopTryNest();
            Tuple::InsertAfter(t, WvmEhMakeFault(info->func, tryTuple));
            tlsContext.tls_12994[state] = 0;
        }
    }
    return info->state;
}
