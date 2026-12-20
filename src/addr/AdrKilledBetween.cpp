#include "tuple.h"

extern int FWvmSafe;
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// The thread's state from offset 8 on, reached through its address (same shape as src/cgintrin/barriers.cpp).
struct ThreadState {
    char pad_0[0xdcec];
    int field_dcec;                                 // 0xdcf4 of the thread's block: the alias check is on
};
extern __declspec(thread) ThreadState tls_8;

// 1 when an instruction after `def` up to, not including, `end` may kill the value of `use`
// (its stores interfere with it, or no alias information is available to say they do not).
// @ 0x101b0270 open 88% layout: the original enters the loop by a jump to its bottom test and keeps the tls block in ebx
int AdrKilledBetween(Tuple *use, Tuple *def, Tuple *end, tagSYM *sym)
{
    Tuple *t = def->next;
    while (t != end) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *d = t->dst; d; d = d->next) {
                ThreadState *state = &tls_8;
                __assume(state != 0);
                if (!state->field_dcec || FWvmSafe)
                    return 1;
                if (ItfPartialInterf(d, use))
                    return 1;
            }
        }
        t = t->next;
    }
    return 0;
}
