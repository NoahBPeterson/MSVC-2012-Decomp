#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    int def;
};

// Gives a destination another type. A temporary with a single definition is its own register again.
// @ 0x10170fe0 exact
void OptChangeDstType(Tuple *dst, TupleType type)
{
    if (dst->type.bits != type.bits) {
        Tuple::ChangeLeafType(dst, type);
        if (dst->kind == 1 && dst->sym->def)
            dst->reg = dst->sym;
    }
}
