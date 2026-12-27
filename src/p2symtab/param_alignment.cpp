#include "symtab.h"
#include "context.h"

struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
void SymChangeAlignment(tagSYM *, unsigned char);

// @ 0x10116fe0 forced 0,5,6,8,1,3,4,7,2~; prio _sym first; reg _sym esi; order 0 11 < 7
void SsrChangeAlignment(tagSYMBOL *sym, unsigned char logAlignment)
{
    FESYMMAP *map = &(*(FESYMMAP *)tlsContext.symbolMap);
    sym->alignmentLog2 = logAlignment;
    __assume(map != 0);
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    tagSYM *be = entry ? entry->beSym : 0;
    if (be)
        SymChangeAlignment(be->base, sym->alignmentLog2 + 1);
}
