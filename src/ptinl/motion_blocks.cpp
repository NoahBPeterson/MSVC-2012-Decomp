#include "block.h"
#include "tuple.h"
#include "ptinl.h"

struct FlowGraph {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};
void SbvFree(tagBV *);
tagBV *SbvCreateFrom(tagBV *);
Tuple *SduMoveExpr(Tuple *);
Tuple *SduTreeTop(Tuple *);

// @ 0x1017d760 forced 0,1,2,9,10,11,3,8,4,7,5,6
void PtInlCodeMotionEnd(tagFUNC *func, tagBLOCKLIST *)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (!(b->flags & 1))
            continue;
        SbvFree(b->field_34);
        b->field_34 = 0;
        SbvFree(b->field_30);
        b->field_30 = 0;
        SbvFree(b->liveIn);
        b->liveIn = 0;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) && t->field_2c) {
                SbvFree((tagBV *)t->field_2c);
                t->field_2c = 0;
            }
        }
    }
}

// @ 0x1017df00 forced 0,1,2,6,7,8,9,10,3,4,5; frame align pad
void PtInlCopyExprOneBlock(Tuple *expr, tagBLOCK *block)
{
    SduMoveExpr(expr);
    Tuple *top = SduTreeTop(expr);
    Tuple *next = expr->next;
    expr->next = 0;
    Tuple *copy = Tuple::CopyUniqueList(top->next, 0);
    expr->next = next;
    for (Tuple *t = copy; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->field_2c) {
            if (block->flags & 1)
                t->field_2c = (int)SbvCreateFrom((tagBV *)t->field_2c);
            else
                t->field_2c = 0;
        }
    }
    Tuple *where = block->first;
    if (where->next->kind == KIND_LABEL)
        where = where->next;
    Tuple::InsertListAfter(where, copy, 0);
}
