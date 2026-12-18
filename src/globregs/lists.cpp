// Lists and sets the global-register pass works on: the per-block sets whose minimal forms it computes, the
// list links of the global registers, and the dummy globreg of the thread.
#include "internal.h"

void SbvAnd(tagBV *a, tagBV *b);

// The dummy globreg: a tagSYM object of its own in every thread's block, at TLS offset 0xdf34, that stands for
// "no global register".
extern __declspec(thread) tagSYM tls_df34;

// The record a global register's field_38 points at, as AddSymToList links through it: its field_10 holds the
// symbol last added to the list the symbol owns. (internal.h leaves tagBV undefined; this object reaches +0x10.)
struct tagBV {
    char pad_0[0x10];                           // 0x0..0xf
    tagSYM *field_10;                           // 0x10
};

// The blocks of a function, as globregs.obj walks them: the next block stands at +0 and the four sets the
// allocator works with at +0x38, +0x3c, +0x48 and +0x4c. (internal.h leaves tagBLOCK undefined.)
struct tagBLOCK {
    tagBLOCK *next;                             // 0x0
    char pad_4[0x34];                           // 0x4..0x37
    tagBV *field_38;                            // 0x38
    tagBV *field_3c;                            // 0x3c
    char pad_40[8];                             // 0x40..0x47
    tagBV *field_48;                            // 0x48
    tagBV *field_4c;                            // 0x4c
};

// tagFUNC to this object: the function's block list hangs off +8 (as reachingname.h has it, a header whose
// first field is the first block).
struct tagBlockList {
    tagBLOCK *head;                             // 0x0
};

struct tagFUNC {
    char pad_0[8];                              // 0x0..0x7
    tagBlockList *blocks;                       // +8
};

// The minimal sets of every block of the function: each block's field_48 is intersected with field_38 and its
// field_4c with field_3c, the sets GrgPropagateSetsForwards has filled in.
// @ 0x1016b690 exact
void GrgComputeMinimalSets(tagFUNC *func)
{
    for (tagBLOCK *b = func->blocks->head; b; b = b->next) {
        SbvAnd(b->field_48, b->field_38);
        SbvAnd(b->field_4c, b->field_3c);
    }
}

// Is sym the thread's dummy globreg?
// @ 0x101a12e0 exact
int GrgIsDummyGlobreg(tagSYM *sym)
{
    return sym == &tls_df34;
}

// Make sym a member of the list whose head symbol is `list`, and return sym: sym's field_34 records the head
// (an int in internal.h, a tagSYM * here); when there is a head, the head's record (field_38) names sym in its
// field_10 from then on; and sym's own record has that slot cleared either way.
// @ 0x101ad3c0 exact
tagSYM *AddSymToList(tagSYM *list, tagSYM *sym)
{
    sym->field_34 = (int)list;
    if (list)
        list->field_38->field_10 = sym;
    sym->field_38->field_10 = 0;
    return sym;
}

// Does any register operand of t, or of the instruction tuples chained through their prev links, refer to sym?
// (A loop over the prev chain, not a recursive call: the original's restart is a short jmp back to the entry.)
// @ 0x101a61e0 forced 0,7,8,1,5,2,4,3,9,6,10,11
int IsSymRefd(Tuple *t, tagSYM *sym)
{
    for (; t->flags & TUPLE_IS_INSTR; t = t->prev) {
        for (Tuple *s = t->src; s; s = s->next)
            if (s->kind == KIND_REG && (tagSYM *)s->field_24 == sym)
                return 1;
    }
    return 0;
}
