// Finding a run of unique definitions, SSA peepholes.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char field_8;
};

Tuple *__fastcall PpFindUniqueDef(Tuple *t, Tuple *src);

// @ 0x1019f720 forced 0,1,2,4,7,10,11,15,16,12,13,14,17,18,8,6,5,3,9; counts entry=1000 bi@5.0=0:0:0 fill; speed off
Tuple *__fastcall PpFindUniqueDefSequence(Tuple *t, Tuple *src, Tuple **out, int *numDefs, int flag)
{
    // The count is separate from the tuples. Its store can cross the opcode test.
    int *__restrict count = numDefs;
    Tuple *p = t;
    Tuple *def;
    while ((def = PpFindUniqueDef(p, src)) != 0) {
        if (flag && def->opcode != 0x13b)
            return p;
        if (*count >= 8)
            return 0;
        int i = *count;
        out[i] = def;
        *count = i + 1;
        if (def->opcode != 0x13b)
            return def;
        src = def->src;
        if (!src)
            return 0;
        if (flag) {
            if (src->kind != 1)
                return def;
            tagSYM *reg = src->reg;
            if (!reg || reg->field_8 != 1)
                return def;
        }
        if (src->kind == 7)
            return def;
        p = def;
    }
    return 0;
}
