// Inserts the profiling entry probe list after the function's entry tuple and gives it the entry's line.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct EntryBlock {
    char field_0[0x1c];
    Tuple *first;
};
struct BlockList {
    EntryBlock *first;
};
struct tagFUNC {
    char field_0[8];
    BlockList *blocks;
    char field_c[0x48 - 0xc];
    int lineBase;
};
static __forceinline unsigned short &Line(Tuple *t)
{
    return *(unsigned short *)&t->line;
}
// @ 0x10253420 exact
void MdmInsertProfileEntry(tagFUNC *func, Tuple *list)
{
    Tuple *entry;
    for (entry = func->blocks->first->first; entry; entry = entry->next)
        if (entry->opcode == 0x595)
            break;
    tlsContext.line = Line(entry);
    if (Line(entry))
        tlsContext.sourceLine = Line(entry) + func->lineBase;
    for (Tuple *t = list; t; t = t->next)
        Line(t) = (unsigned short)tlsContext.line;
    Tuple::InsertListAfter(entry, list, 0);
}
