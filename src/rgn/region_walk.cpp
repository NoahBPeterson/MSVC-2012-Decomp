#include "tuple.h"
#include "context.h"
struct tagREGION {
    int id, kind;
    Tuple *start;
    int field_c;
    tagREGION *parent;
    char field_14[0x48];
    Tuple *first, *last;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFLOWGRAPH { tagBLOCK *entry; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};

static __forceinline tagREGION *parentOf(tagREGION *r)
{
    if (r->kind == 2 || r->kind == 3 || r->kind == 7)
        return r->parent;
    return r->parent->parent;
}

// Inlined Tuple::GetRegion and RgnIs1ContainedBy2.
static __forceinline bool inRegion(Tuple *t, tagREGION *region)
{
    Tuple *p = t;
    while (p && !p->region)
        p = Tuple::FindNextLabelOrInstr(p);
    if (!p) {
        p = t;
        while (p && !p->region)
            p = Tuple::FindPrevLabelOrInstr(p);
    }
    tagREGION *inner = p ? p->region : 0;
    if (!inner || !region)
        return false;
    while (inner) {
        if (inner == region || parentOf(inner) == region)
            return true;
        inner = parentOf(inner);
    }
    return false;
}

static __forceinline Tuple *nextLabelOrInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
    return 0;
}

// @ 0x100e06a0 forced 0,1,2,4,10,11,12,13,14,18,19,20,24,25,28,26,30,31,33,3,15,16,17,21,22,23,32,34,27~,29,5,6,7,8,9; speed off
Tuple *RgnNextTupInRgn(Tuple *t, tagREGION *region)
{
    t = Tuple::FindNextLabelOrInstr(t);
    while (t) {
        if (inRegion(t, region))
            return t;
        t = nextLabelOrInstr(t);
    }
    return 0;
}

// @ 0x10177f10 forced 0,1,2,3,4,16,5,6,13,7,8,12,14,15,9,11,10; reg t229 ecx; speed off
void RgnRethreadRegion(tagREGION *r)
{
    if (tlsContext.tls_11404 && r->kind != 8 && r->kind != 6 && r->kind != 5 && r->kind != 7)
        return;
    if (r->kind == 7)
        return;
    Tuple *prev = 0;
    r->first = 0;
    r->last = 0;
    Tuple *t = tlsContext.func->graph->entry->first;
    while ((t = RgnNextTupInRgn(t, r)) != 0) {
        if (prev && Tuple::FindPrevLabelOrInstr(t) != prev) {
            if (r->first)
                Tuple::MoveRangeBefore(r->last->next, r->first, prev);
            r->first = t;
            r->last = prev;
        }
        prev = t;
    }
    if (r->first)
        Tuple::MoveRangeBefore(r->last->next, r->first, prev);
}
