// @ 0x1017e4c0 forced 0,1,2,5,8,33,34,6,7,3,4,25,32,9,10,11,12,13,14,15,16,31,26/17,18,19,20,23,21,22,24,27,28,29,30; frame align on
// PtInlDeleteBlock: deletes a block of a partial inlinee, moving what has to survive before the end of the block in
// front of it. Tuples 0x598 and 0x599 open and close a scope; `pending` keeps the open ones across blocks.
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK {
    tagBLOCK *next;     // +0
    tagBLOCK *prev;     // +4
    char field_8[0x14];
    Tuple *first;       // +0x1c
    Tuple *last;        // +0x20
};
void FgDeleteBlockAndTuples(tagFUNC *, tagBLOCK *);

void PtInlDeleteBlock(tagFUNC *f, tagBLOCK *blk, Tuple **pending, int moveEh)
{
    Tuple *stack = *pending;
    Tuple *end = blk->last;
    Tuple *t = blk->first->next;

    while (t != end) {
        Tuple *next = t->next;
        unsigned op = t->opcode;
        if (op == 0x598) {                  // push
            Tuple::Unlink(t);
            t->next = stack;
            stack = t;
        } else if (op == 0x599) {           // pop, or move before the previous block's end
            if (stack) {
                Tuple *rest = stack->next;
                Tuple::Free(stack);
                stack = rest;
            } else {
                Tuple::MoveBefore(blk->prev->last, t);
            }
        } else if (moveEh) {
            if (op == 0x57a || op == 0x579 || op == 0x581 || op == 0x57c || op == 0x5a7 || op == 0x5a8) {
                if (op == 0x579) {
                    if (t->src)
                        Tuple::ReplaceSrc(t, t->src, Tuple::MakeIntConst(t->src->type, 0));
                    if (t->dst)
                        Tuple::RemoveDst(t, t->dst);
                }
                Tuple::MoveBefore(blk->prev->last, t);
            } else if (op == 0x57b) {       // a run of destructor actions: move all of it, up to its 0x57c
                int reachedEnd = 0;
                do {
                    Tuple *following = t->next;
                    if (t == blk->last)
                        reachedEnd = 1;
                    if (t->kind != 0x19) {
                        Tuple::MoveBefore(blk->prev->last, t);
                        if (t->opcode == 0x57c) {
                            next = following;
                            break;
                        }
                    }
                    t = following;
                } while (t);
                if (reachedEnd)
                    break;
            }
        }
        t = next;
    }
    *pending = stack;
    FgDeleteBlockAndTuples(f, blk);
}
