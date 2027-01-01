// Puts a function on the list of outlined functions, or takes the module state of the one it came from.
#include "context.h"
#include "fesymbol.h"
class Tuple;
struct FlowBlock { char field_0[0x1c]; Tuple *first; Tuple *last; };
struct FlowGraph { FlowBlock *head; FlowBlock *tail; };
struct tagFUNC;
struct InputState { int field_0[9]; };
struct tagBESYMTAB;
struct OutlinedProc {               // of a procedure that was split off
    tagFUNC *func;
    tagBESYMTAB *symbolTable;
    InputState *state;
    char field_c[0x35];
    unsigned char optLevel;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    FlowGraph *graph;
    char field_c[0xdc];
    unsigned flags;
};
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);
extern "C" long _InterlockedExchangeAdd(long volatile *, long);
#pragma intrinsic(_InterlockedExchangeAdd)
// @ 0x101de460 exact
int OtlEnqueueOutlinedFuncs(tagFUNC *func, unsigned char outlined)
{
    int more = 0;
    tagSYMBOL *sym = func->sym;
    if (!((long &)tlsContext.tls_1156c))
        return 0;
    sym->outlined->func = func;
    if (outlined) {
        ((long &)tlsContext.tls_1156c)++;
        sym->outlined->symbolTable = tlsContext.symtab;
        func->flags |= 0x400000;
        FgBuildNullFlowGraph(func, func->graph->head->first, func->graph->tail->last, 0);
    } else {
        tlsContext.optLevel = sym->outlined->optLevel;
        InputState *state = sym->outlined->state;
        tlsContext.managed = state->field_0[0];
        tlsContext.tls_123f8 = state->field_0[1];
        tlsContext.tls_123fc = state->field_0[2];
        tlsContext.tls_12404 = state->field_0[3];
        tlsContext.tls_12408 = state->field_0[4];
        tlsContext.hasExplicitAlignment = state->field_0[5];
        tlsContext.tls_12414 = state->field_0[6];
        tlsContext.tls_12418 = state->field_0[7];
        tlsContext.tls_12410 = state->field_0[8];
    }
    _InterlockedExchangeAdd(&((volatile long &)tlsContext.tls_6a8), ((long &)tlsContext.tls_1156c));
    if (CGnodes.value && !tlsContext.tls_dd00)
        more = 1;
    return more;
}
