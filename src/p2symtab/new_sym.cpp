#include "fesymbol.h"
#include <string.h>
#include "context.h"
enum tagMEMPOOL { SymbolPool = 4, AlternatePool = 5 };
enum tagSSR_TYPE { Function = 4, Function14 = 14, Function16 = 16 };
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);

// @ 0x10116a60 forced 0,3,4,5,7,8,9,10,11,14,6,1,2,12,13
tagSYMBOL *newsym(tagSSR_TYPE kind, tagMEMPOOL pool)
{
    int size = ssr_sizeof(kind);
    int permanent = pool == SymbolPool || pool == AlternatePool;
    tagSYMBOL *sym;
    if (pool == SymbolPool && (sym = tlsContext.freeSymbols[kind]) != 0) {
        tlsContext.freeSymbols[kind] = sym->next;
        memset(sym, 0, size);
    } else
        sym = (tagSYMBOL *)getmem(pool, size);
    sym->kind = (unsigned char)kind;
    sym->module = tlsContext.module;
    if ((kind == Function14 || kind == Function || kind == Function16) && (tlsContext.module->flags & 2))
        sym->data_54 = getmem(SymbolPool, 29);
    sym->permanent = permanent;
    return sym;
}
