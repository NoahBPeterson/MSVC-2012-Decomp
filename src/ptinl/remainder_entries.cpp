#include "block.h"
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    int field_8;
};
char *getmem(unsigned, unsigned);

// @ 0x1017fee0 forced 0,13,1,12,2,11,3,10,4,5,9,14/6,7,8; shrinkwrap off
tagBLOCKLIST *PtInlEnumRmdrEntries(tagFUNC *func)
{
    tagBLOCKLIST *entries = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (!(b->flags & 1))
            continue;
        for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut) {
            tagBLOCK *dest = arc->destination;
            if ((dest->flags & 1) || dest == func->graph->last)
                continue;
            tagBLOCKLIST *p = entries;
            while (p && p->block != dest)
                p = p->next;
            if (!p) {
                p = (tagBLOCKLIST *)getmem(8, sizeof(*p));
                p->next = entries;
                p->block = dest;
                entries = p;
            }
        }
    }
    return entries;
}
