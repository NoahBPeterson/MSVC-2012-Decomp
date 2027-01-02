#include "func.h"
#include "block.h"
struct tagBLOCK;
struct Edge {
    Edge *nextSucc;
    Edge *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
};

// Spreads each block's incoming set through the loops of the flow graph, back to front.
// @ 0x10086280 forced 0,1,2,6,7,3,5,17,18,19,20,21,22,24,25,26,27,28,29,23,4,8,9,14,10,13,15,16,11,12
void MscSWReachIn(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->lastBlock; b; b = b->prev) {
        for (Edge *e = (Edge *)b->succs; e; e = e->nextSucc) {
            tagBLOCK *last = e->to;
            if (last->reachedIn || last == b) {
                b->in_28 |= last->in_28;
                continue;
            }
            tagBLOCK *first = b;
            for (;;) {
                b->reachedIn = 1;
                for (Edge *f = (Edge *)b->succs; f; f = f->nextSucc) {
                    tagBLOCK *other = f->to;
                    if (!other->reachedIn && other->number < last->number)
                        last = other;
                }
                if (b == last)
                    break;
                b = b->prev;
            }
            int changed;
            do {
                changed = 0;
                tagBLOCK *end = last->prev;
                for (b = first; b != end; b = b->prev) {
                    unsigned old = b->in_28;
                    for (Edge *f = (Edge *)b->succs; f; f = f->nextSucc)
                        b->in_28 |= f->to->in_28;
                    if (old != b->in_28)
                        changed = 1;
                }
            } while (changed);
            b = last;
            break;
        }
        b->reachedIn = 1;
    }
}
