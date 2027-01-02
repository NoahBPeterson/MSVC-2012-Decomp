// Copies the unsafe parameters of a function to protected locals at its entry.
// build: ltcg
#include "bgi_checks_b207.h"
int HasVaAListName(tagSYM *);
tagSYMBOL *BGIMakeProtectedCopy(tagFUNC *, Tuple *, tagSYM *, Tuple *, Tuple *, Tuple **);
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
void GSVisitAllAppearancesFwd(tagFUNC *, Tuple *, Tuple *, void (*)(tagFUNC *, Tuple *, Tuple *));
void BGIReplaceVulnerableAppearances(tagFUNC *, Tuple *, Tuple *);

// The real body (bgi/globals.cpp, 0x101c8780): the whole-program link knows that it leaves edx alone.
__declspec(noinline) int IsObjectParam(tagSYM *sym)
{
    tagSYMBOL *s = sym->symbol;
    return (s->bits & 0x1f) == 6 && !(s->flags & 0x40000000);
}

// @ 0x101c4dd0 forced conv ?BGIMakeProtectedCopy@@YIPAUtagSYMBOL@@PAUtagFUNC@@PAVTuple@@PAUtagSYM@@11PAPAV3@@Z dead=1; frame align pad; reg t348 eax
void BGIShadowUnsafeParams(tagFUNC *fn)
{
    int found = 0;
    int variadic = fn->symbol->flags & 0x40;
    Tuple *entry = Tuple::FindNext(fn->blocks->first->first, 0x17);
    Tuple *next = entry->next;
    SetLine(fn, entry);
    for (Tuple *p = entry->parameters; p; p = p->next) {
        tagSYM *sym = p->sym->first;
        if (variadic && !p->next)
            sym->vulnerable = 0;
        if (HasVaAListName(sym))
            sym->vulnerable = 0;
    }
    Tuple *moved = 0;
    {
        // The list the calls add to lives in this block only: its stack slot is the one `variadic` had.
        Tuple *last = moved;
        for (Tuple *p = entry->parameters; p; p = p->next) {
            tagSYM *sym = p->sym->first;
            if (sym->vulnerable) {
                found = 1;
                tagSYMBOL *symbol;
                if (!IsObjectParam(sym))
                    symbol = BGIMakeProtectedCopy(fn, 0, sym, p, next, &last);
                else
                    symbol = sym->symbol;
                InsertSymbol(&((_tag_NSYMLIST &)tlsContext.unsafeLocals), symbol);
            }
        }
        moved = last;
        if (fn->result && SSGetBESym(fn->result) && SSGetBESym(fn->result)->first->vulnerable) {
            tagSYM *sym = SymMakeUserVar(fn->result);
            Tuple *leaf = Tuple::MakeSym(0x4fc, ((TupleType &)tlsContext.pointerType), sym);
            found = 1;
            BGIMakeProtectedCopy(fn, 0, sym, leaf, next, &last);
            moved = last;
        }
    }
    if (found) {
        if (moved)
            Tuple::InsertBefore(next, moved);
        GSVisitAllAppearancesFwd(fn, entry, next, BGIReplaceVulnerableAppearances);
    }
}
