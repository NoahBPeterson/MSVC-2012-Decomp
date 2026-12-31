// Clearing the scratch list up to (but not including) a block marker.
// build: ltcg
#include "tuple.h"


enum { };

int g_scratch_clear_dummy;
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int flag)
{
    (void)flag;
    g_scratch_clear_dummy = (int)t / 3;
}

// The stub lets the whole-program link drop Remove's unused flag argument; the division keeps edx busy in the callee
// so the caller keeps the next pointer in esi, as the original does.
// @ 0x10193ae0 forced frame align pad
void __fastcall LoptScratchPartialClear(Tuple *t)
{
    Tuple *p = t->next;
    Tuple *next = 0;
    while (p) {
        next = p->next;
        if (p->kind != KIND_BLOCK)
            Tuple::Remove(p, 0);
        p = next;
    }
}
