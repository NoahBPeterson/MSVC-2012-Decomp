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

// Spreads each block's incoming set through the loops of the flow graph, back to front.
// @ 0x10086280 forced 0,1,2,6,7,3,5,17,18,19,20,21,22,24,25,26,27,28,29,23,4,8,9,14,10,13,15,16,11,12
void MscSWReachIn(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->lastBlock; b; b = b->prev) {
        for (Edge *e = b->succs; e; e = e->nextSucc) {
            tagBLOCK *last = e->to;
            if (last->reachedIn || last == b) {
                b->in |= last->in;
                continue;
            }
            tagBLOCK *first = b;
            for (;;) {
                b->reachedIn = 1;
                for (Edge *f = b->succs; f; f = f->nextSucc) {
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
                    unsigned old = b->in;
                    for (Edge *f = b->succs; f; f = f->nextSucc)
                        b->in |= f->to->in;
                    if (old != b->in)
                        changed = 1;
                }
            } while (changed);
            b = last;
            break;
        }
        b->reachedIn = 1;
    }
}
