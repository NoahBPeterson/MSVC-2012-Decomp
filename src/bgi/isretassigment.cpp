// Whether a tuple assigns the function's return value through a hidden return buffer.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagFUNC;
// @ 0x101c87a0 forced 0,1,2,7,8,9,10,3,4,5,6,11,12
int IsRetAssigment(tagFUNC *fn, Tuple *t, Tuple *end)
{
    Tuple *s = t->dst->src;
    if (!s || !s->sym)
        return 0;
    tagSYM *base = s->sym->base;
    tagSYMBOL *symbol = base->symbol;
    if (!symbol) {
        Tuple *at;
        Tuple *def = Tuple::FindDefSym(t, base, &at);
        if (def->opcode != 0x114)
            return 0;
        s = def->src->src;
        if (!s || !s->sym)
            return 0;
        symbol = s->sym->base->symbol;
        if (!symbol)
            return 0;
    }
    if (symbol->storage == 1 && (symbol->field_3f & 0xe) == 6 && symbol->field_35 == 0x26)
        return 1;
    return 0;
}
