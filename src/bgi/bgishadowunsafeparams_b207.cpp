// Copies the unsafe parameters of a function to protected locals at its entry.
// build: ltcg
#define TLS_START 0xa0
#define TLS_STATE tls_a0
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

// @ 0x101c4dd0 open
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
            sym->unsafe = 0;
        if (HasVaAListName(sym))
            sym->unsafe = 0;
    }
    Tuple *last = 0;
    for (Tuple *p = entry->parameters; p; p = p->next) {
        tagSYM *sym = p->sym->first;
        if (sym->unsafe) {
            found = 1;
            InsertSymbol(&TLS_STATE.unsafe, !IsObjectParam(sym) ? BGIMakeProtectedCopy(fn, 0, sym, p, next, &last) : sym->symbol);
        }
    }
    if (fn->result && SSGetBESym(fn->result) && SSGetBESym(fn->result)->first->unsafe) {
        tagSYM *sym = SymMakeUserVar(fn->result);
        Tuple *leaf = Tuple::MakeSym(0x4fc, TLS_STATE.pointerType, sym);
        found = 1;
        BGIMakeProtectedCopy(fn, 0, sym, leaf, next, &last);
    }
    if (found) {
        if (last)
            Tuple::InsertBefore(next, last);
        GSVisitAllAppearancesFwd(fn, entry, next, BGIReplaceVulnerableAppearances);
    }
}
