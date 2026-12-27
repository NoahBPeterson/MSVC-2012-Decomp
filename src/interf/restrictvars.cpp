// Restrict user variables and address-trackable locals (interf.obj).
#include "fleet/tuple_s062.h"
#include "context.h"

// What this reads of tagFUNC: +8 points at the pointer to the function's record, whose +0x1c holds its first tuple.
struct FuncRec {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    char pad_0[8];
    FuncRec **field_8;
};

struct SymLink {
    SymLink *next;
    tagSYM *sym;
};

void __fastcall CreateRestrictUserVarDef(tagSYM *sym, Tuple *def);

// @ 0x10051f80 exact
void __fastcall InsertRestrictUserVarEntryDefs(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext((*func->field_8)->first, 0x17);
    Tuple *after = entry->next;
    for (SymLink *s = (SymLink *)((void *&)tlsContext.tls_ebe8); s; s = s->next)
        CreateRestrictUserVarDef(s->sym, after);
}
