// Keeping the lists of symbols and tuples in order.
#include "color.h"

// @ 0x101b8840 exact
void __fastcall FlagAsNotReallyLastUseEasy(tagSYM *sym, Tuple *t)
{
    Tuple *dst = t->dst;
    unsigned regno = (unsigned)dst->sym28->field_c_int;
    Tuple *p = t;
    for (;;) {
        do {
            p = p->next;
            if (p->kind == 0x19)
                return;
        } while (!(p->flags & 1));
        for (Tuple *q = p->src; q; q = q->next) {
            if (q->kind == 1 && (q->field_1c & 0x4000) &&
                ((unsigned)q->sym28->field_c_int == regno || q->sym28 == sym)) {
                q->field_1c |= 0x200;
                return;
            }
        }
    }
}

// Insert a symbol into a list ordered by (start, order).
// @ 0x101ba0a0 exact
tagSYM *__fastcall InsertInList(tagSYM *sym, tagSYM *list)
{
    sym->flags &= ~1;
    sym->nextList = 0;
    if (!list) {
        list = sym;
    } else if (sym->start > list->start ||
               (sym->start == list->start && sym->order >= list->order)) {
        sym->nextList = list;
        list->prevList = sym;
        list = sym;
    } else {
        tagSYM *cur = list;
        while (sym->start < cur->start ||
               (sym->start == cur->start && sym->order < cur->order)) {
            if (!cur->nextList)
                break;
            cur = cur->nextList;
        }
        if (cur->start > sym->start ||
            (cur->start == sym->start && cur->order > sym->order)) {
            cur->nextList = sym;
            sym->prevList = cur;
        } else {
            sym->nextList = cur;
            sym->prevList = cur->prevList;
            cur->prevList->nextList = sym;
            cur->prevList = sym;
        }
    }
    return list;
}
