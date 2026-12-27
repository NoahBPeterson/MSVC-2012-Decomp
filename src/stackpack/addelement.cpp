// Collect and rank stack symbols by size, then by the number of uses.
#include "tuple.h"
#include <intrin.h>
#include "context.h"
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYMBOL {
    char field_0[0x42];
    unsigned char flags42;
};
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind, flags, flagsA, field_b;
    tagSYM *equiv;
    char field_10[0x14];
    int size;
    char field_28[0xc];
    tagSYM *next, *prev;
    int uses;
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
    if (sym->flagsA & 0x40)
        sym->flagsA |= 4;

    int size = sym->size;
    tagSYM *prev = 0;
    tagSYM *p = head;
    while (p && p->size < size) {
        prev = p;
        p = p->next;
    }
    if (p && p->size == size) {
        for (; p && p->size == size; p = p->next) {
            if (p == sym) {
                int uses = ++p->uses;
                while (prev && prev->uses < uses && prev->size == size)
                    prev = prev->prev;
                if (prev != p->prev) {
                    if (p->next)
                        p->next->prev = p->prev;
                    if (p->prev)
                        p->prev->next = p->next;
                    InsertStackElements(prev, p);
                }
                return;
            }
            prev = p;
        }
    }

    sym->prev = sym->next = 0;
    sym->uses = 1;
    if (prev) {
        if (prev->next)
            prev->next->prev = sym;
        sym->next = prev->next;
        prev->next = sym;
        sym->prev = prev;
    } else {
        if (head)
            head->prev = sym;
        sym->next = head;
        sym->prev = 0;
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
