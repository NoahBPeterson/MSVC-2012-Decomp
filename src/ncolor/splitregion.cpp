// Splitting a region's tup ranges at a position.
#include "ncolregion.h"
#include "ncolranges.h"
char *__fastcall getmem(unsigned pool, unsigned size);

// Positions in the region's definition and use lists.

tagNCOLTUPNUMLIST *NColReverseTupNumList(tagNCOLTUPNUMLIST *);

// @ 0x10222880 exact
tagNCOLREGION *NColSplitRegion(tagNCOLREGION *a, unsigned pos)
{
    tagNCOLREGION *res = (tagNCOLREGION *)getmem(8, sizeof(tagNCOLREGION));
    tagNCOLTUPRGN *tail = 0;
    tagNCOLTUPRGN *r = a->ranges;
    while (r) {
        tagNCOLTUPRGN *next = r->next;
        if (r->end >= pos) {
            // The run that goes to the new region. A name of its own gives the original's registers.
            tagNCOLTUPRGN *moved = r;
            if (r->start >= pos) {
                // whole run moves to the new region
                if (!r->prev)
                    a->ranges = next;
                else
                    r->prev->next = next;
                if (next)
                    next->prev = r->prev;
            } else {
                // the run straddles pos: split it
                tagNCOLTUPRGN *n = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                unsigned start = r->start;   // in a local: written like end, the reloads below take other registers
                if (start <= pos)
                    start = pos;
                n->start = start;
                n->end = r->end > pos ? r->end : pos;
                r->start = r->start < pos - 1 ? r->start : pos - 1;
                r->end = r->end < pos - 1 ? r->end : pos - 1;
                moved = n;
            }
            // append it to the new region's list
            if (!tail) {
                res->ranges = moved;
                moved->prev = 0;
            } else {
                moved->prev = tail;
                tail->next = moved;
            }
            moved->next = 0;
            tail = moved;
        }
        r = next;
    }

    // Reverse the sorted definitions and uses, then prepend each to its side of the split.
    // The first definition visited on each side is its last definition in tuple order.
    tagNCOLTUPNUMLIST *defs = NColReverseTupNumList(a->defs);
    a->defs = 0;
    tagNCOLTUPNUMLIST *uses = NColReverseTupNumList(a->uses);
    a->uses = 0;
    a->firstUse = 0;
    a->lastUse = 0;
    res->firstUse = 0;
    res->lastUse = 0;

    for (tagNCOLTUPNUMLIST *q = defs; q; ) {
        tagNCOLTUPNUMLIST *next = q->next;
        unsigned num = q->position;
        tagNCOLREGION *dst = num >= pos ? res : a;
        q->next = dst->defs;
        dst->defs = q;
        dst->firstUse = num;
        if (dst->lastUse == 0)
            dst->lastUse = num;
        q = next;
    }

    for (tagNCOLTUPNUMLIST *p = uses; p; ) {
        tagNCOLTUPNUMLIST *next = p->next;
        unsigned num = p->position;
        tagNCOLREGION *dst = num >= pos ? res : a;
        p->next = dst->uses;
        dst->uses = p;
        if (dst->firstUse == 0 || dst->firstUse > num)
            dst->firstUse = num;
        if (dst->lastUse < num)
            dst->lastUse = num;
        p = next;
    }

    // Link the new region after a in the list.
    res->next = a->next;
    a->next = res;
    return res;
}
