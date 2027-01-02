// Adding a symbol to a PAS list.
#include "internal.h"

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

char *__fastcall getmem(unsigned pool, unsigned size);

// Put `sym` on the list unless it is on it already; symbols of kind 10 and 11 are never listed.
// @ 0x10070c00 forced 0,1,2,5,7,3,4,6
tagPAS *__fastcall AddToPas(tagPAS *list, tagSYM *sym, int pool)
{
    unsigned char kind = sym->kind;
    if (kind == 10 || kind == 11)
        return list;
    for (tagPAS *p = list; p; p = p->next)
        if (p->sym == sym)
            return list;
    tagPAS *node = (tagPAS *)getmem(pool, 8);
    node->sym = sym;
    node->next = list;
    return node;
}
