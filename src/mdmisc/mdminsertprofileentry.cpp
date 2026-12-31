// Inserts the profiling entry probe list after the function's entry tuple and gives it the entry's line.
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct EntryBlock {
    char field_0[0x1c];
    Tuple *first;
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
