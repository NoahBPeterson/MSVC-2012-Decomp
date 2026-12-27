// fgweight.obj: finding a loop among the loop exits.
#include "context.h"

struct tagLOOP;

// A loop exit in the weighted graph: the exits of a thread hang in one list, each saying which loop it leaves.
struct LoopExitStruct {
    LoopExitStruct *next;                 // 0x00
    tagLOOP *loop;                        // 0x04
};

// The first exit of the thread's list that leaves this loop; 0 when there is none.
// @ 0x10199320 forced 0,3,1,2,4,5
LoopExitStruct *__fastcall WGFindLoop(tagLOOP *loop)
{
    for (LoopExitStruct *e = tlsContext.loopExits; e; e = e->next) {
        if (e->loop == loop)
            return e;
    }
    return 0;
}
