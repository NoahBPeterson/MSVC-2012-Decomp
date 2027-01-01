// Add the read and write effects of restricted pointers at a call.
#include "bottomup.h"
#include "symbol.h"
#include "fesymbol.h"
#include "tuple.h"
#include "accessors.h"
#include "context.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSSRTREE;

struct CallInfo {
    char field_0[0x50];
    BottomUpInformation info;
};

// The call information of a function symbol: the header has it as a call graph node pointer at 0x58.
template<class T> static __forceinline CallInfo *Read_call(T *p)
{
    __assume(p != 0);
    return (CallInfo *)p->field_58_callgraphnode;
}


struct GlobalNode {
    GlobalNode *next;
    tagSYM *item;
};

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
int WpaTupIsNoAliasCall(Tuple *);
int SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);
unsigned IndirPasAux(tagSYM *, tagBV *, unsigned, tagBLOCK *, int *);

// @ 0x100cf330 forced 0,30,1,2,4,5,6,7,8,9,10,12,15,29,16,17,19,24,25,26,27,28,13,14,18,11,20,21,22,23/3
void ItfAddRestrictUserVarDerefSideEffect(Tuple *call, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    int writes = 1, reads = 1;
    tagSSRTREE *globals = 0;
    if (!tlsContext.tls_ebe8)
        return;
    tagSYMBOL *callee;
    if (call->kind != 0x12)
        callee = Tuple::GetCallFeSym(call);
    else
        callee = (tagSYMBOL *)call->src->next->next->sym->owner_18->src->field_24;

    if (CGnodes.value && !tlsContext.tls_dd00 && callee && callee != tlsContext.funcSymbol &&
        callee->kind == 4 && (callee->flags_3b & 0x8000)) {
        if (Read_call(callee)->info.get_ipNoUnknownRefs())
            globals = Read_call(callee)->info.get_ipRefdGlobs();
        if (Read_call(callee)->info.get_ipNoGlobalStateMods())
            writes = 0;
        if (Read_call(callee)->info.get_ipNoGlobalStateRefs())
            reads = 0;
        _ReadWriteBarrier(); // keeps the jump target apart, so that reads is masked as writes is
    } else if (WpaTupIsNoAliasCall(call)) {
        return;
    }

    GlobalNode *entry = tlsContext.tls_ebe8;
    for (GlobalNode *e = entry; e; e = e->next) {
        tagSYM *sym = e->item;
        if (sym->kind == 4 || (!writes && !reads))
            continue;
        if (sym->kind != 5 && PogoMasterFlag.value != 1 && sym->kind != 6 &&
            globals && !SsrTreeFindSymInTree(globals, sym->fe))
            continue;
        int out;
        unsigned pas = IndirPasAux(sym, bv, arg, block, &out);
        if (reads)
            Tuple::AppendSrcSymSet(call, pas);
        if (writes)
            Tuple::AppendDstSymSet(call, pas);
    }
}
