#include "symbol.h"
#include "tuple.h"


// @ 0x1019ff30 forced 0,3,10,11,1/9,2,4,5,6,7,8
int WpaBUIsTempSDSU(Tuple *t)
{
    if (((1u << t->kind) & 6) && t->sym->definition)
        return 1;
    if (!((1u << t->kind) & 6) || t->sym->kind != 3)
        return 0;
    tagSYM *sym = t->sym;
    return !(sym->flags_44 & 2) && sym->last && !(sym->flags_44 & 1) && sym->writer;
}
