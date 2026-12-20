// Whole-program analysis: a global passed by address to a call is unaffected
// by the callee when the callee neither writes nor reads it.
// build: ltcg

struct tagBV;
class Tuple {
public:
    static struct tagSYMBOL *GetCallFeSym(Tuple *t);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long key;                              // 0x28
};
#pragma pack(pop)
struct tagSYM {
    int type;
    tagSYMBOL *symbol;                              // 0x04
    int field_8;
    tagSYM *root;                                   // 0x0c
};
struct tagSSRTREE {
    tagBV *reads;
    tagBV *writes;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;
int WpaSbvTestBit(tagBV *, unsigned long);
tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *sym, int writes);
int WpaSideEffectOfCalleeKnown(Tuple *t);

// @ 0x1016a4a0 open 95% regalloc: the original keeps the global symbol in edi and the call tuple in esi; the build swaps them, and lays the return-0 tail after the return-1 path
int __fastcall WpaGlobalPassedAsParameterIsUnaffectedInCallee(Tuple *call, tagSYM *sym)
{
    tagSYMBOL *global = sym->root->symbol;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    if (WpaSbvTestBit(WpaGetEntryUnaliasedGlobalsAccessed(callee, 1), global->key) ||
        WpaSbvTestBit(WpaGetEntryUnaliasedGlobalsAccessed(callee, 0), global->key))
        return 0;
    if (!WpaSideEffectOfCalleeKnown(call) &&
        (WpaSbvTestBit(WpaModConservativeSummarySideEffect.value->writes, global->key) ||
         WpaSbvTestBit(WpaRefConservativeSummarySideEffect.value->writes, global->key)))
        return 0;
    return 1;
}
