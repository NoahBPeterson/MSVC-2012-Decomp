// Enters an arc into the exit lists of the loops it leaves, or follows the arcs before it to find the exits.
#include "arc.h"
#include "loop.h"
#include "func.h"
#include "block.h"
#include "context.h"
struct tagARC;
char *getmem(unsigned, unsigned);
struct ExitArc {
    ExitArc *next;
    tagARC *arc;
    int isLast;
};
struct LoopExitStruct {
    LoopExitStruct *next;
    tagLOOP *loop;
    ExitArc *arcs;
};
LoopExitStruct *WGFindLoop(tagLOOP *);
// @ 0x10199210 forced 0,3,4,1,5,6,7,9,16,2,10,11,12,13,14,15~,8; frame align on
void WGIdentifyLoopExits(tagARC *arc, tagLOOP *loop, tagLOOP *outer)
{
    arc->destination->flags |= 1;
    for (tagARC *a = arc->source->outgoing; a; a = a->nextOut) {
        if (!(a->destination->flags & 1)) {
            for (;;) {
                LoopExitStruct *exits = WGFindLoop(loop);
                if (!exits) {
                    exits = (LoopExitStruct *)getmem(6, sizeof(LoopExitStruct));
                    exits->next = tlsContext.loopExits;
                    exits->arcs = 0;
                    exits->loop = loop;
                    tlsContext.loopExits = exits;
                }
                ExitArc *item = (ExitArc *)getmem(6, sizeof(ExitArc));
                item->next = exits->arcs;
                item->isLast = 0;
                item->arc = arc;
                exits->arcs = item;
                if (loop == outer) {
                    item->isLast = 1;
                    tlsContext.lastExits[arc->number] = 1;
                    return;
                }
                loop = loop->parent;
            }
        }
    }
    for (tagARC *a = arc->source->outgoing; a; a = a->nextOut)
        tlsContext.lastExits[a->number] = 0;
    for (tagARC *a = arc->source->incoming; a; a = a->nextIn)
        WGIdentifyLoopExits(a, loop, outer);
}
