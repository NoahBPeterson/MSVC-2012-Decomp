// Dependence graph: checking definitions of memory references against earlier definitions.
#include "tuple.h"
#include "context.h"

struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;               // 4
    tagDAGNODE *node;               // 8
    int field_c;                    // 0xc
    unsigned mode;                  // 0x10
};

struct tagDAGNODE {
    char fill_0[8];                 // 0 .. 7
    tagDAGEDGE *predecessors;       // 8
    char fill_c[0x10];              // 0xc .. 0x1b
    Tuple *atom;                    // 0x1c
};

struct tagDAGMEMREFLIST {
    Tuple *tuple;                   // 0
    tagDAGNODE *node;               // 4
    tagDAGMEMREFLIST *next;         // 8
};

typedef int (__fastcall *VolFilter)(Tuple *, Tuple *);

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall ItfTotalInterf(Tuple *a, Tuple *b);
tagDAGEDGE *__fastcall DagMakeDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

// The inlined update walks the predecessor list here as well.
__forceinline tagDAGEDGE *__fastcall DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node)
{
    tagDAGEDGE *e;
    for (e = node->predecessors; e; e = e->next) {
        if (e->node == on)
            break;
    }
    return e;
}

tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode)
{
    tagDAGEDGE *e = DagBackwardDep(on, node);
    if (e) {
        e->mode |= mode;
        return e;
    }
    return DagMakeDep(on, node, mode);
}

int __fastcall ItfInterfVolatileFilter(Tuple *a, Tuple *b, Tuple *c, Tuple *d, VolFilter filter)
{
    unsigned mask = 0x100;
    if (a->kind == 0xb && (a->operandFlags & mask) &&
        (c->kind != 0xb || !(c->operandFlags & mask))) {
        if (!Tuple::HasVolatileSrc(b))
            return 0;
    } else if (c->kind == 0xb && (c->operandFlags & mask) &&
               (a->kind != 0xb || !(a->operandFlags & mask))) {
        if (!Tuple::HasVolatileDst(d))
            return 0;
    }
    return filter(a, c);
}

// @ 0x100e1450 forced 0,29,1,3,5,9,14,20,27,28,31,30,32,21,22,23,24,26,15,16,17,18,4~,10,11,13,19~,25,2~,12,6,7,8; inline ?ItfInterfVolatileFilter@@YIHPAVTuple@@000P6IH00@Z@Z#2 yes; inline ?DagMakeOrUpdateDep@@YIPAUtagDAGEDGE@@PAUtagDAGNODE@@0I@Z#3 yes; frame align pad
void __fastcall DagChkMemrefDefs(Tuple *tuple, tagDAGNODE *node, unsigned int mode, Tuple *extra)
{
    for (tagDAGMEMREFLIST *e = (*(tagDAGMEMREFLIST * *)tlsContext.memoryWrites); e; e = e->next) {
        if (tuple->kind == 6 && tuple->field_28 == 2)
            return;
        if (tuple->kind == 2) {
            if (ItfInterfVolatileFilter(e->tuple, e->node->atom, tuple, extra, ItfTotalInterf)) {
                DagMakeOrUpdateDep(e->node, node, mode);
                return;
            }
        }
        // Keep the tuple reads in their branches so c2 allocates the live
        // values without a priority change or a fixed register.
        if ((e->tuple->operandFlags & 0x2000) && (tuple->kind != 6 || tuple->field_28 != 3)) {
            DagMakeOrUpdateDep(e->node, node, mode);
        } else if (ItfInterfVolatileFilter(e->tuple, e->node->atom, tuple, extra, ItfPartialInterf)) {
            DagMakeOrUpdateDep(e->node, node, mode);
        }
    }
}
