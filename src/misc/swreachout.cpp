#include "func.h"
struct tagBLOCK;
struct Edge {
    Edge *nextSucc;
    Edge *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    Edge *preds;
    Edge *succs;
    char field_10[8];
    unsigned reachedOut : 1;
    unsigned reachedIn : 1;
    unsigned field_18_2 : 30;
    char field_1c[0xc];
    unsigned in;
    unsigned out;
    char field_30[0x88];
    int number;
};

// Spreads each block's outgoing set through the loops of the flow graph, front to back.
// @ 0x10086350 forced 0,1,2,6,7,3,5,17,18,19,20,21,22,24,25,26,27,28,29,23,4,8,9,14,10,13,15,16,11,12
void MscSWReachOut(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->blocks; b; b = b->next) {
        for (Edge *e = b->preds; e; e = e->nextPred) {
            tagBLOCK *last = e->from;
            if (last->reachedOut || last == b) {
                b->out |= last->out;
                continue;
            }
            tagBLOCK *first = b;
            for (;;) {
                b->reachedOut = 1;
                for (Edge *f = b->preds; f; f = f->nextPred) {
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
                    unsigned old = b->out;
                    for (Edge *f = b->preds; f; f = f->nextPred)
                        b->out |= f->from->out;
                    if (old != b->out)
                        changed = 1;
                }
            } while (changed);
            b = last;
            break;
        }
        b->reachedOut = 1;
    }
}
