#include "func.h"
#include "block.h"
struct Edge {
    Edge *nextSucc;
    Edge *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
};

// Spreads each block's outgoing set through the loops of the flow graph, front to back.
// @ 0x10086350 forced 0,1,2,6,7,3,5,17,18,19,20,21,22,24,25,26,27,28,29,23,4,8,9,14,10,13,15,16,11,12
void MscSWReachOut(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->blocks; b; b = b->next) {
        for (Edge *e = (Edge *)b->preds; e; e = e->nextPred) {
            tagBLOCK *last = e->from;
            if (last->reachedOut || last == b) {
                b->out_2c |= last->out_2c;
                continue;
            }
            tagBLOCK *first = b;
            for (;;) {
                b->reachedOut = 1;
                for (Edge *f = (Edge *)b->preds; f; f = f->nextPred) {
                    tagBLOCK *other = f->from;
                    if (!other->reachedOut && other->number > last->number)
                        last = other;
                }
                if (b == last)
                    break;
                b = b->next;
            }
            int changed;
            do {
                changed = 0;
                tagBLOCK *end = last->next;
                for (b = first; b != end; b = b->next) {
                    unsigned old = b->out_2c;
                    for (Edge *f = (Edge *)b->preds; f; f = f->nextPred)
                        b->out_2c |= f->from->out_2c;
                    if (old != b->out_2c)
                        changed = 1;
                }
            } while (changed);
            b = last;
            break;
        }
        b->reachedOut = 1;
    }
}
