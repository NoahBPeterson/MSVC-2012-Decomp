// Gives the stack variable for a temporary of the given number, making it the first time.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct tagSYMTAB;
enum tagSSR_TYPE { SSR_NONE, SSR_LOCAL };
enum PutSymFlags { PUT_NONE };
#pragma pack(push, 1)
#pragma pack(pop)
struct tagFUNC { char field_0[0x18]; tagSYMTAB *symtab; };
struct TempEntry {
    TempEntry *next;
    tagSYMBOL *sym;
    unsigned long number;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
char *getmem(unsigned pool, unsigned size);
tagSYMBOL *symtablook(tagMOD *, tagSYMTAB *, unsigned long);
int ssr_sizeof(tagSSR_TYPE);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
void SsrSegmap(tagSYMBOL *, int);
long datalloc(tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
// @ 0x10116630 forced 0,3,4,1,2,5,6,11,7,9,10,8; frame align pad; prio entry last
tagSYMBOL *do_allotemp(tagFUNC *func, unsigned long number, int type, int size, int alignment, int isFixed)
{
    for (TempEntry *e = tlsContext.temps; e; e = e->next)
        if (e->number == number)
            return e->sym;
    TempEntry *entry = (TempEntry *)getmem(0, sizeof(TempEntry));
    entry->next = tlsContext.temps;
    tlsContext.temps = entry;
    entry->number = number;
    tagSYMBOL *sym = symtablook(tlsContext.module, func->symtab, number);
    if (!sym) {
        sym = (tagSYMBOL *)getmem(0, ssr_sizeof(SSR_LOCAL));
        sym->storage = 1;
        sym->mod = tlsContext.module;
        sym->field_36_5 = 0;
        sym->name = 0;
        SSSetKey(sym, newkey());
        sym->flags |= 0x2000;
        sym->field_3f_1_3 = 1;
        sym->type_3b_0 = type;
        sym->scope = 4;
        sym->size = size;
        sym->alignment_40_4 = alignment - 1;
        sym->field_35 = 0x26;
        sym->field_40_0 = 1;
        if (isFixed)
            sym->field_42 |= 0x20;
        SsrSegmap(sym, 0);
        datalloc(sym);
        sym = putsym(func->symtab, sym, PUT_NONE);
    }
    entry->sym = sym;
    tagSYMLIST *item = (tagSYMLIST *)getmem(0, sizeof(tagSYMLIST));
    item->sym = sym;
    item->next = ((tagSYMLIST *&)tlsContext.tls_108c0);
    ((tagSYMLIST *&)tlsContext.tls_108c0) = item;
    return sym;
}
