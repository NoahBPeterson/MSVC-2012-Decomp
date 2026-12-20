// build: ltcg
// Follows the single-definition chain of a tuple back to the lifetime's first leaf.
#include "tuple.h"

struct RefLifetimeInfo { Tuple *first; char field_4[0x20]; };
struct SymRange { char field_0[0x14]; int field_14; };   // what Tuple::sym points at here

class RefCountingOpt {
    Tuple *DefinedBySingleLifetime(Tuple *t, RefLifetimeInfo *info);
    bool IsTrackableLifetimeInSsa(Tuple *t);
};

bool __fastcall sub_1004b980(Tuple *t);   // IsTrackableLifetime, as a function that does not read `this`

// Stand-in body (the real one is at 0x1004b9b0): under LTCG the original caller knows it does not read `this`.
__declspec(noinline) bool RefCountingOpt::IsTrackableLifetimeInSsa(Tuple *t)
{
    return t->ud_link && sub_1004b980(t);
}

// @ 0x1017c3a0 open 100% layout: the original keeps the loop head with its exit inline and moves the two xor-zero ternary arms and the return-0 to the end; this build rotates the loop and leaves the arms inline
Tuple *RefCountingOpt::DefinedBySingleLifetime(Tuple *t, RefLifetimeInfo *info)
{
    for (;;) {
        if (!Tuple::CmpLeafs(info->first, t))
            return t;
        Tuple *def = t->ud_link->ud_link;
        if (def->opcode != 0x510)
            return 0;
        def = def->src;
        int a = ((1 << def->kind) & 0xe) ? ((SymRange *)def->sym)->field_14 : 0;
        int b = ((1 << t->kind) & 0xe) ? ((SymRange *)t->sym)->field_14 : 0;
        if (a != b || !IsTrackableLifetimeInSsa(def))
            return 0;
        t = def;
    }
}
