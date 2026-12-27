// The loop live-out test used by the induction-variable combination data.
#include "tuple.h"
#include "context.h"

struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// The part of a symbol's equivalence chain that the live-out test walks.
struct LoopOutSym {
    char field_0[0xc];
    LoopOutSym *equiv;
    LoopOutSym *nextEquiv;
    char field_14[0xc];
    unsigned long bitIndex;
    int base;
    int size;
};

// @ 0x1015f4e0 forced 0,1,7,8,2,5,6,9,10,11,3,4~
// A tuple is live out of a loop when its symbol, or an equivalent overlapping symbol,
// has a bit in the live-out vector.
unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t)
{
    unsigned char result = 0;
    if ((1u << t->kind) & 6) {
        LoopOutSym *sym = (LoopOutSym *)t->sym;
        for (LoopOutSym *other = sym->equiv; other; other = other->nextEquiv) {
            if (sym == other ||
                (sym->size < other->base + other->size &&
                 other->size < sym->base + sym->size)) {
                if (SbvTestBit(tlsContext.liveOut, other->bitIndex)) {
                    result = 1;
                    break;
                }
            }
        }
    }
    return result;
}
