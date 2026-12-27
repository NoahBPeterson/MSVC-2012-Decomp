// build: ltcg
// EhRenameStates (ehexcept.obj): assign the exception-handling state of every block by walking the
// block graph depth first. A block remembers the state it was entered with, its tuples move the
// running state (push for the state tuples, the state itself into every instruction), and when the
// successors are done the state is popped back to the remembered one.
#include "tuple.h"
#include "context.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagEDGE {
    tagEDGE *next_succ;                    // 0x00
    tagEDGE *next_pred;                    // 0x04
    struct tagBLOCK *src;                  // 0x08
    struct tagBLOCK *dst;                  // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                        // 0x00
    tagBLOCK *prev;                        // 0x04
    tagEDGE *preds;                        // 0x08
    tagEDGE *succs;                        // 0x0c
    char pad_10[8];
    unsigned flags;                        // 0x18
    Tuple *first;                          // 0x1c
    Tuple *last;                           // 0x20
    char pad_24[0x70 - 0x24];
    int state;                             // 0x70
};

struct StateEntry {
    Tuple *tuple;                          // 0x00
    int state;                             // 0x04
    StateEntry *outer;                        // 0x08
};

void EhPushState(Tuple *t, tagBLOCK *block);

// The callee leaves edx alone, which its caller relies on.
__declspec(noinline) void EhPopState(Tuple *, tagBLOCK *)
{
    tlsContext.tls_dbfc = tlsContext.tls_dbfc->outer;
    if (tlsContext.tls_dbfc->tuple)
        tlsContext.tls_dbf8 = tlsContext.tls_dbfc->state;
    else
        tlsContext.tls_dbf8 = -1;
}

static __forceinline int movesState(Tuple *t)
{
    return t->opcode == 0x581 || t->opcode == 0x57e || t->opcode == 0x548;
}

// @ 0x10085130 forced 0,1,19,20,28,29,3,4,5,21,22,7,8,15,16,17,18,26,27,9,10,11,23,24,25,13,14,2,12,30,31,6; frame align on; speed off; conv ?EhPushState@@YIXPAVTuple@@PAUtagBLOCK@@@Z dead=1; counts entry=1000 bi@33.0=0:0:0 bi@49.0=0:0:0 fill; order 0 3 < 4 < 5 < 6 < 11
void EhRenameStates(tagBLOCK *block)
{
    int inHandler = 0;
    block->flags |= 1;
    block->state = tlsContext.tls_dbf8;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (movesState(t))
            EhPushState(t, block);
        if (t->flags & TUPLE_IS_INSTR)
            t->field_2c = tlsContext.tls_dbf8;
        if (inHandler || t->opcode == 0x54e)
            inHandler = 1;
    }
    if (!inHandler) {
        for (tagEDGE *e = block->succs; e; e = e->next_succ) {
            tagBLOCK *succ = e->dst;
            if (!(succ->flags & 1) || succ->state < tlsContext.tls_dbf8)
                EhRenameStates(succ);
        }
    }
    for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
        if (movesState(t))
            EhPopState(t, block);
        _ReadWriteBarrier(); // block->first is read again every time round
    }
}
