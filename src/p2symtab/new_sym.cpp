#include <string.h>
enum tagMEMPOOL { SymbolPool = 4, AlternatePool = 5 };
enum tagSSR_TYPE { Function = 4, Function14 = 14, Function16 = 16 };
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
struct tagSYMBOL {
    tagSYMBOL *next;
    int field_4;
    tagMOD *module;
    char field_c[0x28];
    unsigned char kind, field_35;
    unsigned char field_36 : 5;
    unsigned char permanent : 1;
    char field_37[0x1d];
    char *data;
};
extern __declspec(thread) tagSYMBOL *tls_3bc[];
extern __declspec(thread) tagMOD *tls_850;
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);

// @ 0x10116a60 forced 0,3,4,5,7,8,9,10,11,14,6,1,2,12,13
tagSYMBOL *newsym(tagSSR_TYPE kind, tagMEMPOOL pool)
{
    int size = ssr_sizeof(kind);
    int permanent = pool == SymbolPool || pool == AlternatePool;
    tagSYMBOL *sym;
    if (pool == SymbolPool && (sym = tls_3bc[kind]) != 0) {
        tls_3bc[kind] = sym->next;
        memset(sym, 0, size);
    } else
        sym = (tagSYMBOL *)getmem(pool, size);
    sym->kind = (unsigned char)kind;
    sym->module = tls_850;
    if ((kind == Function14 || kind == Function || kind == Function16) && (tls_850->flags & 2))
        sym->data = getmem(SymbolPool, 29);
    sym->permanent = permanent;
    return sym;
}
