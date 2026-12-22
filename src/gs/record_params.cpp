// build: ltcg
#include "tuple.h"
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite {};
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
struct ThreadState { char field_0[0xdd00]; int field_dd00; };
__declspec(thread) ThreadState tls_0;
class BottomUpInformation {
    char field_0[0x28];
    unsigned ipSecureParamsBv;
    bool CanWriteRealValue();
public:
    void set_ipSecureParamsBv(unsigned mask) {
        if (CanWriteRealValue())
            ipSecureParamsBv = mask;
    }
};
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tls_0.field_dd00 == 0;
}
struct Summary {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
struct tagSYMBOL {
    char field_0[0x58];
    Summary *summary;
};
struct ShadowParam {
    char field_0[0x3c];
    int field_3c;
};
struct tagSYM {
    char field_0[12];
    ShadowParam *shadow;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct Graph { tagBLOCK *first; };
struct tagFUNC {
    tagSYMBOL *symbol, *hiddenParam;
    Graph *graph;
};
tagSYM *SSGetBESym(tagSYMBOL *);
void GSInitShadowParams(tagFUNC *, Tuple *);
void GSMarkParamCands(tagFUNC *, Tuple *, Tuple *);
void GSVisitAllAppearancesFwd(tagFUNC *, Tuple *, Tuple *, void (*)(tagFUNC *, Tuple *, Tuple *));
void GSPropagateVulnerable();
void GSCleanupShadowParams();

// @ 0x10051ad0 forced 0,5,1,3,4,6,10,11,12,2,7,8,9
void GSRecordVulnerableParameters(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext(func->graph->first->first, 0x17);
    tagSYMBOL *sym = func->symbol;
    GSInitShadowParams(func, entry);
    GSVisitAllAppearancesFwd(func, entry, func->graph->first->first, GSMarkParamCands);
    GSPropagateVulnerable();
    unsigned mask = 0;
    unsigned index = func->hiddenParam != 0;
    for (Tuple *p = entry->parameters; p; p = p->next) {
        if (!p->sym->shadow->field_3c)
            mask |= 1u << index;
        if (++index == 32)
            break;
    }
    if (func->hiddenParam && SSGetBESym(func->hiddenParam) &&
        !SSGetBESym(func->hiddenParam)->shadow->field_3c)
        mask |= 1;
    sym->summary->bottomUp.set_ipSecureParamsBv(mask);
    GSCleanupShadowParams();
}
