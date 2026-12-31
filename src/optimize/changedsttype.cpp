#include "symbol.h"
#include "tuple.h"

// Gives a destination another type. A temporary with a single definition is its own register again.
// @ 0x10170fe0 exact
void OptChangeDstType(Tuple *dst, TupleType type)
{
    if (dst->type.bits != type.bits) {
        Tuple::ChangeLeafType(dst, type);
        if (dst->kind == 1 && dst->sym->def_int)
            dst->reg = dst->sym;
    }
}
