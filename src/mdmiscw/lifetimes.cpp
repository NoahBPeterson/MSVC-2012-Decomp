// Lifetime tracking in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"
#include "context.h"

// The compiler state consulted while renaming lifetimes.  The thread-local at
// offset 0x11534 holds a pointer to the table whose block list starts at +0x10.
struct tagBESYMTAB {
    char field_0[0x10];
    void *head_10;
};

// @ 0x101f7900 forced 0,1,2,6,7,8,9,3,4,5,10,11,12
void WvmIdentifyLifetimes(tagFUNC *func)
{
    void *p = *(void **)((char *)func + 8);
    void *blocks = *(void **)((char *)p + 4);
    for (void *s = *(void **)((char *)blocks + 0x20); s; s = *(void **)((char *)s + 0x18)) {
        if (*(unsigned char *)((char *)s + 0xd) & 1) {
            tagSYM *c = *(tagSYM **)((char *)s + 0x34);
            if (c && c->kind_c == 2)
                WvmCheckForLifeDef((Tuple *)c, (Tuple *)s);
        } else if (*(unsigned char *)((char *)s + 0xc) == 0x17) {
            for (void *d = *(void **)((char *)s + 0x2c); d; d = *(void **)((char *)d + 4))
                WvmCheckForLifeDef((Tuple *)d, (Tuple *)s);
        }
    }
}

// @ 0x101f8560 exact
void WvmRenameLifetimes(tagFUNC *func)
{
    tagBESYMTAB *state = tlsContext.symtab;
    for (void *b = state->head_10; b; b = *(void **)b) {
        for (unsigned char *e = (unsigned char *)b + 0xc;
             e < *(unsigned char **)((char *)b + 4); e += 0x64) {
            if (e[8] == 0x10)
                continue;
            *(int *)(e + 0x38) = 0;
        }
    }
    WvmIdentifyLifetimes(func);
    tagSYM **syms = WvmCreateLifetimeSyms(func);
    WvmReplaceSyms(func, syms);
}

// @ 0x101f9450 exact
tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *list, Tuple *t)
{
    tagSYM *sym = (tagSYM *)t;
    void *mid;
    if (sym->kind_c != 0x17)
        mid = *(void **)((char *)sym->undo_list + 0x24);
    else
        mid = list;
    tagWVMUNDOINFO *u = *(tagWVMUNDOINFO **)((char *)mid + 0x38);
    if (u) {
        do {
            if (*(tagSYM **)((char *)u + 8) == sym)
                return u;
            u = *(tagWVMUNDOINFO **)u;
        } while (u);
    }
    return 0;
}

// What this function reads of a tagSYM.
struct OverlapSym {
    TupleType type;
    char field_4[0x24];
    int offset;                 // 0x28: its offset in the storage it shares with its equivalents
};
static __forceinline bool IsMultiByte(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

// @ 0x101f7a50 exact
int WvmIsMBSpecialOverlap(tagSYM *a, tagSYM *b)
{
    const OverlapSym *x = (const OverlapSym *)a, *y = (const OverlapSym *)b;
    if (x == y)
        return 0;
    TupleType xt = x->type, yt = y->type;
    if ((IsMultiByte(xt) || IsMultiByte(yt)) && (xt.bits & 0xfff) == (yt.bits & 0xfff) && x->offset == y->offset)
        return 1;
    return 0;
}
