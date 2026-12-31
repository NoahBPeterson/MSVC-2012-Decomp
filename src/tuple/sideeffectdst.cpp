#include "tuple.h"
struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;
};

// 1 when writing this operand is visible outside: a side effect in it, or a marked symbol.
// @ 0x100d1d40 exact
unsigned char Tuple::QuerySideEffectDst(Tuple *t)
{
    if (QuerySideEffectHelper(t, 0) || (t->kind == 2 && (t->sym->flags_a & 1)))
        return 1;
    return 0;
}
