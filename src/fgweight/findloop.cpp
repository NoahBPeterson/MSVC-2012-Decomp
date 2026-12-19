// fgweight.obj: finding a loop among the loop exits.

struct tagLOOP;

// A loop exit in the weighted graph: the exits of a thread hang in one list, each saying which loop it leaves.
struct LoopExitStruct {
    LoopExitStruct *next;                 // 0x00
    tagLOOP *loop;                        // 0x04
};

extern __declspec(thread) unsigned char tls_0[];      // the thread state, read by offset

// The first exit of the thread's list that leaves this loop; 0 when there is none.
// @ 0x10199320 open 75% layout: the original keeps the loop's test at its top and jumps back to it (a loop the
// profile left unrotated); this build rotates the loop and so needs no separate zero return
LoopExitStruct *__fastcall WGFindLoop(tagLOOP *loop)
{
    for (LoopExitStruct *e = *(LoopExitStruct **)&tls_0[0xdc6c]; e; e = e->next) {
        if (e->loop == loop)
            return e;
    }
    return 0;
}
