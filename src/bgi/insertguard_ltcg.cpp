// build: ltcg
// InsertGuardAfter and BGIAllocateUnsafeLocal (bgi.obj). The whole-program link knows that ShouldInsertGuard and
// SSGetBESym leave ecx (the symbol) alone, so the symbol stays in ecx over both calls, and that InsertGuardAfter does
// not read its second argument. ShouldInsertGuard (bgi/analysis.cpp, 0x101c8df0) and
// SSGetBESym (p2symtab-accessors/attributes.cpp, 0x1005fc70) below are the real bodies.
#include "fleet/bgi_s028.h"
#include "context.h"

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &(*(BeSymMap *)tlsContext.symbolMap);
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->field_28 & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

__declspec(noinline) int ShouldInsertGuard(tagSYMBOL *sym)
{
    tagSYMLIST *a = (tagSYMLIST *)tlsContext.unsafeLocals[1];
    tagSYMLIST *b = (tagSYMLIST *)tlsContext.unsafeLocals[2];
    if (sym == a->symbol || sym == b->symbol || sym == a->next->symbol)
        return 0;
    return 1;
}

// Keep eight bytes free behind a local that ends less than eight bytes before the next multiple of 16. The __assume makes
// the size a value of its own, loaded before the offset.
// @ 0x101c7430 forced frame align pad
__declspec(noinline) void InsertGuardAfter(tagSYMBOL *sym, int)
{
    if (!ShouldInsertGuard(sym))
        return;
    int size = SSGetBESym(sym)->offset_24;
    __assume(size >= 0);
    int end = sym->offset + size;
    unsigned pad = ((end + 15) & ~15) - end;
    if (pad >= 8)
        return;
    allotemp(8, 16);
}

// @ 0x101c4010 exact
void BGIAllocateUnsafeLocal(tagSYMBOL *sym)
{
    int size = SSGetBESym(sym)->sym->index;
    sym->flags |= 0x800;
    int align = 1 << (sym->field_40 >> 4);
    sym->offset = allotemp(size, align);
    InsertGuardAfter(sym, align);
}
