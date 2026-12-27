// build: ltcg
// Symbol helpers in mdmiscw.obj.
#include "context.h"
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[4];
    unsigned hash;
    char field_2c[8];
    unsigned char kind, field_35, flags36;
    char field_37[8];
    unsigned char flags3f;
};
struct tagSYM {
    char field_0[8];
    unsigned char field_8;
};
struct MapEntry {
    MapEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};

// The lookup preserves ecx for SymMakeUserVar on a miss.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    MapEntry *entry = ((MapEntry **)tlsContext.symbolMap)[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}
tagSYM *SymMakeUserVar(tagSYMBOL *);
int to_be_emitted(tagSYMBOL *, int);
void WvmAllocLocal(tagSYM *);

// @ 0x101f6260 forced frame align on
void WvmAllocUnrefLocal(tagSYMBOL *sym)
{
    if (sym->kind != 1)
        return;
    if ((sym->flags3f & 0xe) != 2)
        return;
    if (sym->field_35 == 0x26)
        return;
    if (sym->flags & 0x800)
        return;
    tagSYM *be = SSGetBESym(sym);
    if (!be)
        be = SymMakeUserVar(sym);
    if (be->field_8 != 4)
        return;
    int addr_taken = (sym->flags36 >> 5) & 1;
    to_be_emitted(sym, addr_taken);
    WvmAllocLocal(be);
}
