// build: ltcg /Ob1
#include "fesymbol.h"
#include "tuple.h"
enum tagMEMPOOL { SymbolPool = 0 };
char *namestring2(tagSYMBOL *, unsigned char);
char *pstrdup(const char *, tagMEMPOOL);

// Keep the pragma live in edx across the search.
Tuple *Tuple::FindNextInstr(Tuple *t)
{
    do {
        t = t->next;
    } while (t && !(t->flags & TUPLE_IS_INSTR));
    return t;
}

// The unused argument drops when the unlink operation is visible to LTCG.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x100b2bc0 forced 0,1,8,10,12,13,9,2,5,7,6,11/3,4; frame align pad; reg _ref$1 edi
void Tuple::RemoveLabel(Tuple *label)
{
    tagSYMBOL *symbol = (tagSYMBOL *)label->indirectSym;
    unsigned char kind = symbol->field_35;
    if (!kind || kind == 0x5a) {
        if (kind == 0x5a && !symbol->name)
            symbol->name = pstrdup(namestring2(symbol, 0), SymbolPool);
        Tuple *pragma = MakePragma(0x59e);
        pragma->field_28 = (int)symbol;
        Tuple *where = FindNextInstr(label);
        InsertBefore(where ? where : label, pragma);
    }
    if (symbol->flags47 & 1)
        RemoveNBRefLabel(label);
    for (Tuple *ref = label->dst; ref; ref = ref->next)
        RemoveNBRefLabel(ref);
    Remove(label, 0);
}
