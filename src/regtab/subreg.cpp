#include "symbol.h"
#include "tuple.h"


// The part of a register with this size and offset, or 0.
// @ 0x101b0ff0 forced 0,1,2,5,6,8,3,4,7,9
tagSYM *RegGetSubRegIfCan(tagSYM *reg, int size, int offset)
{
    for (tagSYM *s = reg->root; s; s = s->nextEquiv)
        if (size == s->size && offset == s->offset && s->type.BaseType() == reg->type.BaseType())
            return s;
    return 0;
}
