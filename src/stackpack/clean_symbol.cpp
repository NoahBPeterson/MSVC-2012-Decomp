// build: ltcg /Ob1
#include "fesymbol.h"
#include "symbol.h"
#include "context.h"
struct MapEntry { MapEntry *next; tagSYMBOL *symbol; tagSYM *backEnd; };

// Both lookups use the same symbol in ecx in the linked build.
tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    MapEntry *entry = ((MapEntry **)tlsContext.symbolMap)[sym->number & 0x3ff];
    while (entry && entry->symbol != sym)
        entry = entry->next;
    return entry ? entry->backEnd : 0;
}

char *getmem(unsigned, unsigned);
struct Local { Local *next; tagSYMBOL *symbol; };
class StackPack {
    Local *locals;
    static void initSymbolForCleanStackAllocHelper(void *, tagSYMBOL *);
    void initSymbolForCleanStackAlloc(tagSYMBOL *);
public:
    static int NeedFreshStack();
};

// @ 0x10192000 forced 0,1,2,3,4,5,6,7,10/8,9
void StackPack::initSymbolForCleanStackAlloc(tagSYMBOL *sym)
{
    if (sym->kind != 1 || (sym->storage_3f & 14) != 2)
        return;
    if (NeedFreshStack()) {
        sym->flags &= ~0x800;
        Local *entry = (Local *)getmem(8, sizeof(Local));
        entry->symbol = sym;
        Local **link = &locals;
        while (*link && (*link)->symbol->number < sym->number)
            link = &(*link)->next;
        entry->next = *link;
        *link = entry;
    } else if (SSGetBESym(sym)) {
        sym->flags &= ~0x800;
        SSGetBESym(sym)->equiv->flags &= ~0x20;
    }
}

void StackPack::initSymbolForCleanStackAllocHelper(void *context, tagSYMBOL *sym)
{
    ((StackPack *)context)->initSymbolForCleanStackAlloc(sym);
}
