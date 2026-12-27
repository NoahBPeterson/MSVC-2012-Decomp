// Whether a call may have side effects, asking the call graph summary of the callee when there is one.
// Whether the leaf's kind is one of the kinds in the mask.
#include "context.h"
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
struct CallSummary {
    char field_0[0xfc];
    unsigned field_fc_0 : 8, noSideEffects : 1, field_fc_9 : 23;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x19];
    CallSummary *info;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    char field_10[0x14];
    union { tagSYM *sym; tagSYMBOL *symbol; };
    char field_28[8];
    Tuple *src, *dst;
    char field_38[9];
    unsigned char callFlags;
    char field_42[6];
    unsigned char field_48;
    static int CallHasIEEE(Tuple *);
    static int QueryCallSsrSideEffect(tagSYMBOL *);
    static int QueryCallSideEffect(Tuple *);
};
enum FPMOperation { FPM_OP_29 = 0x1d };
unsigned char FPMOperationIsAllowed(FPMOperation);
// The function a call goes to, when it is known.
static __forceinline tagSYMBOL *CalleeOf(Tuple *t)
{
    Tuple *callee = t->src;
    if (callee->kind == 4)
        return callee->symbol;
    if (In(callee->kind, 0x1e)) {
        tagSYMBOL *fe = callee->sym->base->symbol;
        if (fe && (fe->bits & 0x400))
            return fe;
    }
    return 0;
}
// Whether the summary says the function has no side effects.
static __forceinline bool SummaryHasNoSideEffects(tagSYMBOL *fe)
{
    if (CGnodes.value && !tlsContext.tls_dd00 && fe->info)
        return fe->info->noSideEffects;
    return false;
}
// @ 0x1010ab20 forced 0,1,2,3,8,9,10,12,13,14,15,16,17,18,19,21,23,25,24,4,5,7,6,22~,20/11
int Tuple::QueryCallSideEffect(Tuple *t)
{
    if (!CGnodes.value || tlsContext.tls_dd00)
        return 1;
    tagSYMBOL *fe = CalleeOf(t);
    if (!fe || (t->callFlags & 1))
        return 1;
    if (FPMOperationIsAllowed(FPM_OP_29) && CallHasIEEE(t))
        return 1;
    if ((t->callFlags & 4) || fe->storage != 4 || !(fe->bits & 0x8000))
        return 1;
    if (!WpaBUPass.value && SummaryHasNoSideEffects(fe) && !(t->field_48 & 1))
        return 1;
    return QueryCallSsrSideEffect(fe);
}
