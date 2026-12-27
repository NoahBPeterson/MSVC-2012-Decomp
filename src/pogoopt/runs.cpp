// build: ltcg
// Profile-guided block layout: orders a function's traces and moves its blocks into that order.
#include "context.h"

class Tuple;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    tagSYMBOL *symbol;                  // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;                // 0x08
};
struct TRACEBLOCK { TRACEBLOCK *next; tagBLOCK *block; };
struct tagTRACE { tagTRACE *next; TRACEBLOCK *blocks; };

typedef tagTRACE *(__fastcall *TRACEORDER)(tagFUNC *, tagTRACE *, tagBLOCK *);
extern const TRACEORDER g_1001d518;           // the way to order the live traces

tagTRACE *__fastcall PogoOptFormTraces(tagFUNC *, tagBLOCK **);
int __fastcall PogoOptTraceIsDead(tagTRACE *);
tagBLOCK *__fastcall PogoOptReorderTrace(tagBLOCK *, tagTRACE *, tagFUNC *, int);
tagBLOCK *__fastcall PogoOptSeparateDeadTraces(tagFUNC *, tagTRACE **);
void __fastcall PogoOptSeparateDeadCode(tagFUNC *, tagBLOCK *);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgOptimizeLabelBranch(tagFUNC *);
void __fastcall FgDeleteUnusedLabels(tagFUNC *);

// The body from pogo.cpp (0x102161a0): with it in the link c2 sees that the addresses of `live` and `dead` are not
// kept, so `live` shares its stack slot with `first`.
__declspec(noinline) void __fastcall PogoOptSplitTraces(tagTRACE *t, tagTRACE **live, tagTRACE **dead)
{
    tagTRACE **dp = dead;
    tagTRACE **lp = live;
    while (t) {
        if (PogoOptTraceIsDead(t)) {
            *dp = t;
            dp = (tagTRACE **)t;
        } else {
            *lp = t;
            lp = (tagTRACE **)t;
        }
        t = t->next;
    }
    *lp = 0;
    *dp = 0;
}

// The live traces come first, in the order g_1001d518 gives them, then the dead ones. The flag to PogoOptReorderTrace
// is set for the first trace of each run and for the first trace that goes to the cold section.
// @ 0x10213cb0 forced conv ?PogoOptFormTraces@@YIPAUtagTRACE@@PAUtagFUNC@@PAPAUtagBLOCK@@@Z dead=1; conv ?PogoOptReorderTrace@@YIPAUtagBLOCK@@PAU1@PAUtagTRACE@@PAUtagFUNC@@H@Z dead=2
tagTRACE *__fastcall PogoOptBuildRuns(tagFUNC *func)
{
    tagTRACE *traces = PogoOptFormTraces(func, 0);
    CContext *state = &tlsContext;
    __assume(state != 0);                       // keeps the address in a register of its own
    if (state->profileMode && traces) {
        tagTRACE *live, *dead;
        PogoOptSplitTraces(traces, &live, &dead);
        tagBLOCK *last = func->graph->first;
        live = g_1001d518(func, live, last);
        for (tagTRACE *t = live; t; t = t->next)
            last = PogoOptReorderTrace(last, t, func, t == live);
        if (dead) {
            tagBLOCK *first = PogoOptSeparateDeadTraces(func, &dead);
            tagTRACE *head = dead;
            for (tagTRACE *t = head; t; t = t->next)
                last = PogoOptReorderTrace(last, t, func, t == head || t->blocks->block == first);
            PogoOptSeparateDeadCode(func, first);
        }
    }
    FgFreeDomInfoGraph(func->graph);
    FgFreeExistingGraph(func);
    FgCoalesceLabels(func);
    FgOptimizeLabelBranch(func);
    FgDeleteUnusedLabels(func);
    return traces;
}
