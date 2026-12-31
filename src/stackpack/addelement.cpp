// Collect and rank stack symbols by size, then by the number of uses.
#include "symbol.h"
#include "tuple.h"
#include <intrin.h>
#include "context.h"
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYMBOL {
    char field_0[0x42];
    unsigned char flags42;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker, *last;
};
struct Graph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x50];
    unsigned char frameFlags;
    char field_5d[0x87];
    unsigned flags;
};

class StackPack {
    char field_0[8];
    int count;
    char field_c[0x10];
    tagSYM *head;
protected:
    void InsertStackElements(tagSYM *after, tagSYM *element);
    void AddStackElement(tagSYM *, int);
    void FindStackElementInTuple(Tuple *, int);
    void CollectStackElements(tagFUNC *);
};

// @ 0x10091770 forced 0,1,2,5,7,8,9,10,11,12,13,14,15,27,28,30,34,16,20,17,18,19,21,35,22,23,24,25,26,31,33,29,32,6/3,4
void StackPack::AddStackElement(tagSYM *sym, int)
{
    if (sym->symbol && sym->symbol == tlsContext.tls_dd1c)
        return;
    if (tlsContext.func->frameFlags & 1) {
        tagSYMBOL *symbol = sym->equiv->symbol;
        if (symbol && (symbol->flags42 & 0x80))
            return;
    }
    if (sym->flags_a & 0x40)
        sym->flags_a |= 4;

    int size = sym->size;
    tagSYM *prev = 0;
    tagSYM *p = head;
    while (p && p->size < size) {
        prev = p;
        p = p->next_34;
    }
    if (p && p->size == size) {
        for (; p && p->size == size; p = p->next_34) {
            if (p == sym) {
                int uses = ++p->uses_3c_int;
                while (prev && prev->uses_3c_int < uses && prev->size == size)
                    prev = prev->nextGroup;
                if (prev != p->nextGroup) {
                    if (p->next_34)
                        p->next_34->nextGroup = p->nextGroup;
                    if (p->nextGroup)
                        p->nextGroup->next_34 = p->next_34;
                    InsertStackElements(prev, p);
                }
                return;
            }
            prev = p;
        }
    }

    sym->nextGroup = sym->next_34 = 0;
    sym->uses_3c_int = 1;
    if (prev) {
        if (prev->next_34)
            prev->next_34->nextGroup = sym;
        sym->next_34 = prev->next_34;
        prev->next_34 = sym;
        sym->nextGroup = prev;
    } else {
        if (head)
            head->nextGroup = sym;
        sym->next_34 = head;
        sym->nextGroup = 0;
        head = sym;
    }
    ++count;
}

// @ 0x10091550 forced 0,3,1,4,5,6,7,8,9,10,23,11,12,20,22,24,25,26,30,2/13,14,15,16,17,18,19,21,27,28,29; conv ?AddStackElement@StackPack@@IAEXPAUtagSYM@@H@Z dead=2; conv ?FindStackElementInTuple@StackPack@@IAEXPAVTuple@@H@Z dead=2
void StackPack::CollectStackElements(tagFUNC *func)
{
    Tuple *entry = func->graph->first->marker->next;
    for (;;) {
        if (!entry || entry->kind == 0x17)
            break;
        entry = entry->next;
    }
    // A function graph always includes the entry tuple.
    for (Tuple *arg = entry->parameters; arg; arg = arg->next)
        if (arg->kind == 2)
            AddStackElement(arg->sym->equiv, 0);

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        for (Tuple *t = b->marker->next; ; t = t->next) {
            if (t == b->last)
                break;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if (t->kind == 0x15 && t->opcode == 0x555) {
                for (Tuple *in = t->inlineList; in; in = in->next)
                    if (in->flags & TUPLE_IS_INSTR)
                        FindStackElementInTuple(in, 0);
            } else {
                FindStackElementInTuple(t, 0);
            }
        }
    }
    if (tlsContext.profileMode && tlsContext.tls_107e8 && !(func->flags & 0x80000)) {
        // The profile symbol is reloaded for the call after the flag check.
        _ReadWriteBarrier();
        AddStackElement(tlsContext.tls_107e8, 0);
    }
}
