// Marks the subsidiary symbols of a symbol as referenced when they belong to the current module.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct tagSUBS {
    tagSYMBOL *first;
    tagSYMBOL *sym;
};
#pragma pack(push, 1)
#pragma pack(pop)
int ModMarkSymAsReferenced(tagSYMBOL *sym, int flags);
void ModAddNotReadyList(tagSYMBOL *sym);
static __forceinline int MarkInModule(tagSYMBOL *s)
{
    return s && s->module == tlsContext.module && ModMarkSymAsReferenced(s, 0);
}

// @ 0x10116460 forced 0,22/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21; conv ?ModMarkSymAsReferenced@@YIHPAUtagSYMBOL@@H@Z dead=1; frame align pad
void ModMarkSubsidiariesAsReferenced(tagSYMBOL *sym)
{
    if (!sym->subs)
        return;
    if (MarkInModule(sym->subs->sym))
        ModAddNotReadyList(sym->subs->sym);
    tagSYMBOL *s = sym->subs->first;
    if (!s)
        return;
    if (MarkInModule(s))
        ModAddNotReadyList(s);
    if (!(s->typeInfo & 0x8000))
        return;
    if (MarkInModule(s->sub92))
        ModAddNotReadyList(s->sub92);
    if (MarkInModule(s->sub96))
        ModAddNotReadyList(s->sub96);
    if (MarkInModule(s->sub9a))
        ModAddNotReadyList(s->sub9a);
}
