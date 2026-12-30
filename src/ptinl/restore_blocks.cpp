#include "bitvector.h"
#include "flowblocks.h"
enum WPA_PHASE { WPAP_BOTTOMUP = 2 };
void FgFreeExistingGraph(tagFUNC *);
void WpaBUEnterFunc(tagFUNC *, WPA_PHASE);
void PtInlProcessInstr(tagFUNC *, Tuple *, tagBV *, tagBV *, int);

// @ 0x10181210 forced frame align pad
void PtInlRestoreOrigFunc(tagFUNC *func, Tuple *first, Tuple *last)
{
    FgFreeExistingGraph(func);
    Tuple::FreeList(Tuple::FindNext(func->graph->first->marker, 0x17)->next);
    func->graph->first->marker = Tuple::MakeBlock();
    func->graph->last->last = Tuple::MakeBlock();
    func->graph->first->marker->next = first;
    first->prev = func->graph->first->marker;
    func->graph->last->last->prev = last;
    last->next = func->graph->last->last;
}

// @ 0x1017e7d0 forced 0,1,3,4,5,6,7,8,9,11,13,12~,2,10; shrinkwrap off; prio end last; speed off
void PtInlKeepBlock(tagFUNC *func, tagBLOCK *block, Tuple *list, tagBV *bits, tagBV *other)
{
    if (bits && bits->head)
        WpaBUEnterFunc(func, WPAP_BOTTOMUP);
    Tuple *end = block->last;
    Tuple *next;
    for (Tuple *t = block->marker->next; t != end; t = next) {
        next = t->next;
        // The linked callee ignores the final int; the caller pushes the live end pointer.
        if (t->flags & TUPLE_IS_INSTR)
            PtInlProcessInstr(func, t, bits, other, (int)end);
    }
    Tuple *where = block->marker;
    if (where->kind == KIND_LABEL)
        where = where->next;
    while (list) {
        next = list->next;
        Tuple::MoveAfter(where, list);
        list = next;
    }
}
