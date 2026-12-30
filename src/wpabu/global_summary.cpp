#include "bitvector.h"
#include "tuple.h"
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base;
};
struct tagSYMBOL { char field_0[0x28]; unsigned long number; };
struct tagSSRTREE { int field_0; tagBV *bits; };
class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, WpaBUPass, PogoMasterFlag;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals, WpaDynInitializerSideEffect;
enum tagMEMPOOL { WpaPool = 5 };
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
void PogoPrepInit();
int WpaSideEffectOfCalleeKnown(Tuple *);
tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *, int);
int WpaSbvTestBit(tagBV *, unsigned long);

static __forceinline tagBV *NewSummaryBits()
{
    tagBV *bits = BvAllocPbv(WpaPool);
    bits->pool = WpaPool;
    return bits;
}

// @ 0x10136760 forced 0,2/1; shrinkwrap off; spill k8
void WpaBottomUpEnter()
{
    NoCodeGenPass.value = 1;
    WpaBUPass.value = 1;
    if (PogoMasterFlag.value == 2)
        PogoPrepInit();
    WpaModConservativeSummarySideEffect.value = (tagSSRTREE *)getmem(WpaPool, sizeof(tagSSRTREE));
    WpaModConservativeSummarySideEffect.value->bits = NewSummaryBits();
    WpaRefConservativeSummarySideEffect.value = (tagSSRTREE *)getmem(WpaPool, sizeof(tagSSRTREE));
    WpaRefConservativeSummarySideEffect.value->bits = NewSummaryBits();
    WpaInitializedTrackableGlobals.value = NewSummaryBits();
    WpaDynInitializerSideEffect.value = NewSummaryBits();
}

// @ 0x1016a4a0 forced 0,1,2,3,4,5,7,6; reg global edi; reg call esi
int WpaGlobalPassedAsParameterIsUnaffectedInCallee(Tuple *call, tagSYM *sym)
{
    tagSYMBOL *global = sym->base->symbol;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    if (WpaSbvTestBit(WpaGetEntryUnaliasedGlobalsAccessed(callee, 1), global->number) ||
        WpaSbvTestBit(WpaGetEntryUnaliasedGlobalsAccessed(callee, 0), global->number))
        return 0;
    if (!WpaSideEffectOfCalleeKnown(call) &&
        (WpaSbvTestBit(WpaModConservativeSummarySideEffect.value->bits, global->number) ||
         WpaSbvTestBit(WpaRefConservativeSummarySideEffect.value->bits, global->number)))
        return 0;
    return 1;
}
