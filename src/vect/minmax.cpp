// build: /O2
// Min/max statement creation in the vectoriser. The original was compiled for speed (the profile): `mov esp, ebp /
// pop ebp` epilogues copied into each exit.
#include "vect.h"

// The body stands here (it counts in subscript.cpp) because the link then knows that it does not keep the address it is
// given: sub1 and sub2 may live in registers after the calls.
struct VectSym {
    char field_0[0x18];
    Tuple *field_18;
};

__declspec(noinline) Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript *&sub)
{
    if (((1 << t->kind) & 6) != 0) {
        VectSym *sym = (VectSym *)t->sym;
        Tuple *m = sym->field_18;
        if (m && m->opcode == 0x512) {
            Subscript *s = (Subscript *)m->field_14;
            m = m->src;
            sub = s;
            return m;
        }
    }
    sub = 0;
    return t;
}

// The two memory references and their subscript lists are separate locals (VECT_GetSubscriptedMemref returns the
// reference and sets a Subscript pointer; VECT_MatchLeafs takes both): the frame is the original's 0x20 bytes.
// @ 0x101eae00 forced frame align pad
bool __fastcall VECT_TryCreateMinMaxStmt(Tuple *t, QuestionInfo &b, Tuple *extra)
{
    unsigned char op = b.field_28;
    if (op < 3 || op > 6)
        return false;
    Tuple *base = t->src;
    Subscript *sub1, *sub2;
    Tuple *ref1 = VECT_GetSubscriptedMemref(base, sub1);
    Tuple *ref2 = VECT_GetSubscriptedMemref(base->next, sub2);
    Tuple *b20 = b.field_20, *b24 = b.field_24;
    Subscript *m = 0;
    if (b24->kind == 6 && b.field_18 == 0)
        m = (Subscript *)b.field_14->field_14;
    unsigned long which;
    if (VECT_MatchLeafs(b20, 0, ref1, sub1) && VECT_MatchLeafs(b24, m, ref2, sub2)) {
        which = (op == 6 || op == 4) ? 0x558 : 0x557;
    } else if (VECT_MatchLeafs(b20, 0, ref2, sub2) && VECT_MatchLeafs(b24, m, ref1, sub1)) {
        // The sources matched the other way round: the other opcode.
        which = (op == 6 || op == 4) ? 0x557 : 0x558;
    } else {
        return false;
    }
    // A defining SSA value with more than one real use stops it.
    Tuple *u = b.field_18;
    if (u && u->dst->kind == 2 && (u->dst->field_14 & 3) &&
        SsaCountRealUses((unsigned)u->dst->field_14 >> 2) != 1)
        return false;
    VECT_CreateMinMaxStmt(t, b, which, extra);
    return true;
}
