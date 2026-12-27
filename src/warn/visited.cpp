#include "tuple.h"
#include "context.h"

struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
    unsigned flags;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned flags;
    Tuple *marker, *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned long lineBase;
};

// @ 0x10101250 forced 0,1,2,3,4,5,6,10,11,12,7,8,9
void WrnVirtualConstantFoldComparePropagateVisited(tagFUNC *func)
{
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            if (!(b->flags & 1) || !b->incoming)
                continue;
            unsigned visited = 0;
            for (tagARC *arc = b->incoming; arc; arc = arc->nextIn)
                visited |= arc->flags & 1;
            if (!visited) {
                changed = 1;
                b->flags &= ~1;
                for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut)
                    arc->flags &= ~1;
            }
        }
    } while (changed);
}

unsigned short *und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned, int, ...);

// @ 0x101b4100 exact
void WrnReturnEmitWarning(tagFUNC *func, int number)
{
    Tuple *t = Tuple::FindPrev(func->graph->last->last, 0x18);
    ((unsigned &)tlsContext.line) = t->line;
    if (t->line)
        ((unsigned long &)tlsContext.sourceLine) = func->lineBase + t->line;
    warning(1, number, und_namew(func->symbol, 0));
}

void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tlsContext.profileMode) &State_1073c()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (tlsContext.profileMode)&)state->profileMode);
}

// @ 0x10108570 forced 0,6/1,2,3,4,5; frame align pad
void WrnFixExitGotoArcs(tagFUNC *func)
{
    if (State_1073c() != 2)
        return;
    tagBLOCK *sink = func->graph->last->incoming->source;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        if (b->last->prev->opcode == 0x54e)
            FgChangeSink(b->outgoing, sink, func);
}

int FgFixScopeGotoFlow(tagFUNC *);
void WrnRemoveFalseWVMFlow(tagFUNC *, Tuple *);
struct Handler {
    char field_0[0x38];
    Tuple *target;
};
struct Scope {
    char field_0[0x10];
    Handler *handler;
    char field_14[0x84];
    Tuple *firstTarget, *secondTarget;
};

// @ 0x101ab880 forced 0,1,2,3,10,11,12,4,8,9/5,6,7
void WrnFixWVMEhFlow(tagFUNC *func)
{
    FgFixScopeGotoFlow(func);
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        switch (t->opcode) {
        case 0x56d: {
            Scope *scope = (Scope *)t->field_3c;
            if (scope->firstTarget)
                WrnRemoveFalseWVMFlow(func, scope->firstTarget);
            if (scope->secondTarget)
                WrnRemoveFalseWVMFlow(func, scope->secondTarget);
            break;
        }
        case 0x57d: {
            Scope *scope = (Scope *)t->field_3c;
            if (scope->handler->target)
                WrnRemoveFalseWVMFlow(func, scope->handler->target);
            break;
        }
        }
    }
}
