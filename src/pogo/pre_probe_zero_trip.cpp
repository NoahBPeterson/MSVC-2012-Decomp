#include "zero_trip.h"
#include "context.h"

static __forceinline tagFUNC *FunctionOf(tagPROBEINFO *probe)
{
    return probe->site->inlinee ? *probe->site->inlinee : ((tagFUNC *&)tlsContext.funcSymbol);
}

// Before the calls of a loop test are copied: their counts in the call graph are no longer known.
// @ 0x10205cc0 exact
int __fastcall PogoPreProbeZeroTripTest(tagBLOCK *block)
{
    int same = 1;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->kind != KIND_CALL)
            continue;
        tagPROBEINFO *probe = t->probe;
        if (!probe)
            continue;
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        if (!callee)
            continue;
        tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee((tagCALLGRAPHNODE *)FunctionOf(probe)->frameRegister_58, callee);
        if (!edge)
            continue;
        tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, probe->number);
        if (NoCodeGenPass.value || !site)
            continue;
        site->count = -1;
        if (probe->flags_49 & CALL_8) {
            probe->flags_49 &= ~CALL_8;
            same = 0;
        }
    }
    return same;
}
