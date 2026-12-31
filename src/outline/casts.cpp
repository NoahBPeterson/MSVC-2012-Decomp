// Inserting casts for the arguments of an outlined function.
#include "func.h"
#include "fleet/tuple_s062.h"
#include "context.h"


// @ 0x101de700 exact
void __fastcall OtlInsertProperArgumentCasts(tagFUNC *func)
{
    if (!tlsContext.argumentCasts)
        return;
    Tuple *t = Tuple::FindNext((Tuple *)(*func->head)->block, 0x17);
    t = Tuple::FindNextInstr(t);
    Tuple::InsertListAfter(t->prev, tlsContext.argumentCasts, 0);
}
