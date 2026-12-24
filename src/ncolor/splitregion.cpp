// Splitting a region's tup ranges at a position.
char *__fastcall getmem(unsigned pool, unsigned size);

// Positions in the region's definition and use lists.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    tagNCOLTUPRGN *prev;                            // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLREGION {
    tagNCOLREGION *next;                            // 0x0
    tagNCOLREGION *field_4;                         // 0x4
    void *field_8;                                  // 0x8
    void *field_c;                                  // 0xc
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    struct tagSYM *reg;                             // 0x1c
    struct tagNCOLLOAD *loads;                      // 0x20
    unsigned lo;                                    // 0x24, first definition or use
    unsigned hi;                                    // 0x28, last definition or use
    char pad_2c[0x14];
};

tagNCOLTUPNUMLIST *NColReverseTupNumList(tagNCOLTUPNUMLIST *);

// @ 0x10222880 forced spill t437#2
tagNCOLREGION *NColSplitRegion(tagNCOLREGION *a, unsigned pos)
{
    tagNCOLREGION *res = (tagNCOLREGION *)getmem(8, sizeof(tagNCOLREGION));
    tagNCOLTUPRGN *tail = 0;
    tagNCOLTUPRGN *r = a->ranges;
    while (r) {
        tagNCOLTUPRGN *next = r->next;
        if (r->end >= pos) {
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
                n->start = r->start > pos ? r->start : pos;
                unsigned end = r->end;   // in a local: written like start, the reloads below swap eax and ebx
                if (end <= pos)
                    end = pos;
                n->end = end;
                unsigned before = pos - 1;
                r->start = r->start < before ? r->start : before;
                r->end = r->end < before ? r->end : before;
                r = n;
            }
            // append r to the new region's list
            if (!tail) {
                res->ranges = r;
                r->prev = 0;
            } else {
                r->prev = tail;
                tail->next = r;
            }
            r->next = 0;
            tail = r;
        }
        r = next;
    }

    // Reverse the sorted definitions and uses, then prepend each to its side of the split.
    // The first definition visited on each side is its last definition in tuple order.
    tagNCOLTUPNUMLIST *defs = NColReverseTupNumList(a->defs);
    a->defs = 0;
    tagNCOLTUPNUMLIST *uses = NColReverseTupNumList(a->uses);
    a->uses = 0;
    a->lo = 0;
    a->hi = 0;
    res->lo = 0;
    res->hi = 0;

    for (tagNCOLTUPNUMLIST *q = defs; q; ) {
        tagNCOLTUPNUMLIST *next = q->next;
        unsigned num = q->num;
        tagNCOLREGION *dst = num >= pos ? res : a;
        q->next = dst->defs;
        dst->defs = q;
        dst->lo = num;
        if (dst->hi == 0)
            dst->hi = num;
        q = next;
    }

    for (tagNCOLTUPNUMLIST *p = uses; p; ) {
        tagNCOLTUPNUMLIST *next = p->next;
        unsigned num = p->num;
        tagNCOLREGION *dst = num >= pos ? res : a;
        p->next = dst->uses;
        dst->uses = p;
        if (dst->lo == 0 || dst->lo > num)
            dst->lo = num;
        if (dst->hi < num)
            dst->hi = num;
        p = next;
    }

    // Link the new region after a in the list.
    res->next = a->next;
    a->next = res;
    return res;
}
