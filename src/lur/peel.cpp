// Peeling a loop in the loop unroller (lur.obj).
#include "context.h"
#pragma pack(push, 1)
#pragma pack(pop)
class Tuple;
struct tagFUNC;
struct tagLOOP;

Tuple *__fastcall LurGuardAndPeel(tagFUNC *fn, tagLOOP *loop, int count, Tuple **guard, int flags);
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *tuple);

// @ 0x101d3160 exact
void __fastcall LurPeelLoop(tagFUNC *fn, tagLOOP *loop, int count)
{
    struct { Tuple *first; Tuple *guard; } guards;
    LurGuardAndPeel(fn, loop, count, &guards.guard, 0);
    if (tlsContext.profileMode == 2)
        PogoLurGuardAndPeel(loop, 0, 0);
}
