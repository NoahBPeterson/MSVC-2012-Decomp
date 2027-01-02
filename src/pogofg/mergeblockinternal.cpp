// build: ltcg
// PogoFgMergeBlockInternal (pogofg.obj): relies on LTCG knowing Tuple::Unlink preserves ecx.
#include "fleet/pogofg_s048.h"

__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x1020d520 exact
void __fastcall PogoFgMergeBlockInternal(tagFUNC *func, tagBLOCK *to, tagBLOCK *from, int flag)
{
    tagGRAPHEDGE *edge = GrFindEdge((tagGRAPHNODE *)to, (tagGRAPHNODE *)from);
    if (edge)
        GrDeleteEdge((tagGRAPH *)func->graph, edge);
    if (!flag)
        to->succs_int = from->succs_int;
    from->succs_int = 0;
    for (tagBLOCK *cur = (tagBLOCK *)to->succs_int; cur; cur = (tagBLOCK *)cur->next)
        *(tagBLOCK **)&cur->incoming = to;
    to->last = from->last;
    Tuple *first = (Tuple *)from->first;
    Tuple::Unlink(first);
    Tuple::Free(first);
    if (from->bv_9c)
        BvFreePbv(from->bv_9c);
    GrDeleteNode((tagGRAPH *)func->graph, (tagGRAPHNODE *)from);
}
