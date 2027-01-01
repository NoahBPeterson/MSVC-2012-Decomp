// "Two definitions, two uses" predicate, SSA peepholes.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"




// @ 0x101a4c20 forced 0,2,3,4,5,7,8,6,1
int __fastcall PpIsTwoDTwoU(Tuple *t)
{
    int r = 1;
    if (!((1 << t->kind) & 6))
        return 0;
    tagSYMBOL *s = t->sym->sym;
    if (s->kind_8 != 3 || s->offset != 0 || s->field_40_int != 2 || s->field_44 != 2)
        r = 0;
    return r;
}
