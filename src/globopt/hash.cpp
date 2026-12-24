// Hash-table rebuild and rehash helpers of the global optimiser.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(line)

extern __declspec(thread) int tls_dcbc;         // line of the instruction being rebuilt
extern __declspec(thread) int tls_dcb0;         // that line plus the function's base
extern __declspec(thread) unsigned char tls_de61;

struct tagSYM {
    char pad_0[0x18];
    Tuple *field_18;
    void *field_1c;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};

struct tagFLOWGRAPH {
    tagBLOCK *head;
    tagBLOCK *tail;
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0x3c];
    int baseLine;
};

void GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c, unsigned char d);
unsigned char GoptLocalForwardCopyPropagation(Tuple *t);

// Nonzero for a register or symbol leaf. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int LeafMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100a6240 forced 0,1,2,12,13,21,22,27,3,4,5,6,7,14,15,16,26,17,18,20,9,10,11,23,24,25~,8,19; slot _mask$3390 -12; slot _use$3327 -8; speed off; counts entry=1000 L24#1=0/1 fill
void GoptRebuildHashTable(tagFUNC *fn)
{
    Tuple *t;
    for (t = fn->graph->head->first; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->dst && LeafMask(t->dst))
            t->dst->sym->field_1c = 0;
    }

    Tuple *end = fn->graph->tail->last;
    Tuple *next;
    for (t = fn->graph->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        tls_dcbc = Read_line(t);
        if (Read_line(t))
            tls_dcb0 = Read_line(t) + fn->baseLine;
        if (t->opcode == 0x510) {
            Tuple *dst = t->dst;
            if (LeafMask(dst) && dst->sym->field_18 && GoptLocalForwardCopyPropagation(t))
                continue;
        }
        if (t->opcode == 0x53d) {
            Tuple *use;
            if (Tuple::FindUse(t, &use)->kind == 0x10)
                continue;
        } else if (t->kind == 0x10) {
            t = t->src->sym->field_18;
        }
        GoptRehashLexicalHelper(t, 1, 0, 1, 0);
    }
    tls_de61 = 0;
}
