// build: ltcg /Ob1
#include "fesymbol.h"
struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char flags;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagBV;
struct tagSSRTREE { int field_0; tagBV *bits; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

int WpaEntryIsInWPAScope(tagSYMBOL *sym);
tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym);

// Keep the scope checks visible so the caller can reuse entry in ecx.
int WpaEntryHasUnknownUnaliasedSideEffect(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = WpaChkEntryCG(sym);
    return node ? (node->flags >> 2) & 1 : 1;
}
tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *, int);
int WpaSbvTestBit(tagBV *, unsigned long);

namespace InterProceduralRestrictAnalysis {
class GlobalSideEffectNode {
    tagSYMBOL *global, *entry;
    bool IsSideEffected();
};

// @ 0x101376a0 forced 0,1/2,3,4,5,6,7,8
bool GlobalSideEffectNode::IsSideEffected()
{
    if (WpaEntryHasUnknownUnaliasedSideEffect(entry))
        return true;
    unsigned long id = global->id;
    if (WpaSbvTestBit(WpaGetEntryUnaliasedGlobalsAccessed(entry, 1), id) ||
        WpaSbvTestBit(WpaModConservativeSummarySideEffect.value->bits, id) ||
        WpaSbvTestBit(WpaGetEntryUnaliasedGlobalsAccessed(entry, 0), id))
        return true;
    return WpaSbvTestBit(WpaRefConservativeSummarySideEffect.value->bits, id) ? true : false;
}
}

tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym)
{
    return Ltcg.value && WpaEntryIsInWPAScope(sym) ? sym->node : 0;
}
int WpaEntryIsInWPAScope(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->kind != 4 || !(sym->typeInfo & 0x8000))
        return 0;
    unsigned kind = (sym->typeInfo >> 5) & 15;
    return kind == 5 || kind == 3;
}
