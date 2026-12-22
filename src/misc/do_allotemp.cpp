// Gives the stack variable for a temporary of the given number, making it the first time.
struct tagMOD;
struct tagSYMTAB;
enum tagSSR_TYPE { SSR_NONE, SSR_LOCAL };
enum PutSymFlags { PUT_NONE };
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;
    int field_4;
    tagMOD *mod;
    char field_c[0x10];
    int size;
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;
    unsigned char field_35;
    unsigned char field_36_0 : 5;
    unsigned char field_36_5 : 1;
    unsigned char field_36_6 : 2;
    int field_37;
    unsigned type : 5;
    unsigned scope : 4;
    unsigned field_3b_9 : 23;
    unsigned char field_3f_0 : 1;
    unsigned char field_3f_1 : 3;
    unsigned char field_3f_4 : 4;
    unsigned char field_40_0 : 1;
    unsigned char field_40_1 : 3;
    unsigned char alignment : 4;
    unsigned char field_41;
    unsigned char field_42;
};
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
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;
    char field_854[0xeda4];
    TempEntry *temps;
    char field_f5fc[0x12c4];
    tagSYMLIST *symbols;
};
extern __declspec(thread) ThreadState tls_0;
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
    for (TempEntry *e = tls_0.temps; e; e = e->next)
        if (e->number == number)
            return e->sym;
    TempEntry *entry = (TempEntry *)getmem(0, sizeof(TempEntry));
    entry->next = tls_0.temps;
    tls_0.temps = entry;
    entry->number = number;
    tagSYMBOL *sym = symtablook(tls_0.module, func->symtab, number);
    if (!sym) {
        sym = (tagSYMBOL *)getmem(0, ssr_sizeof(SSR_LOCAL));
        sym->storage = 1;
        sym->mod = tls_0.module;
        sym->field_36_5 = 0;
        sym->field_4 = 0;
        SSSetKey(sym, newkey());
        sym->flags |= 0x2000;
        sym->field_3f_1 = 1;
        sym->type = type;
        sym->scope = 4;
        sym->size = size;
        sym->alignment = alignment - 1;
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
    item->next = tls_0.symbols;
    tls_0.symbols = item;
    return sym;
}
