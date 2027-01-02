// Exception-handling symbol tables (except.obj).
#include "seh.h"

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10225c50 exact
tagSYM *__fastcall SehSymLook(sehSymFilterDefTab *tab, unsigned long key)
{
    sehSymFilterDef *e = tab->buckets[key & 0xf];
    while (e) {
        if (e->sym->flags_20 == key)
            return e->sym;
        e = e->next;
    }
    return 0;
}

// @ 0x10225c70 exact
void __fastcall SehSymPutSym(sehSymFilterDefTab *tab, tagSYM *sym)
{
    sehSymFilterDef *e = (sehSymFilterDef *)getmem(8, 8);
    e->sym = sym;
    unsigned idx = sym->flags_20 & 0xf;
    e->next = tab->buckets[idx];
    tab->buckets[idx] = e;
}
