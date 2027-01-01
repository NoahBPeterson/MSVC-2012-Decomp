// build: ltcg /Ob1
// Collects the parameters, this included, that would be restrict if the callers agree, and notes what each of them depends on.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "bitvector.h"

struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagCALLGRAPHNODE;
struct tagMOD {
    int field_0;
    int field_4;
    char field_8[0x10];
    int field_18;
    int field_1c;
    char field_20[0x368];
    unsigned char field_388;
};
#pragma pack(push, 1)
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagGRAPHBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {};
class FunctionRestrictnessNode : public RestrictnessNode {};
class ParameterPreservesRestrictnessNode : public RestrictnessNode {};
bool SymbolRestrictnessPending(tagSYMBOL *symbol);
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent, RestrictnessNode *source);
}
struct tagCALLGRAPHNODE {
    char field_0[0x3c];
    tagBV *almostRestrictParams;    // 0x3c
};
enum tagMEMPOOL { POOL_BITS = 5 };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
template<int Pool, class T, class A, class B> T *Allocate(A &&a, B &&b);
namespace InterProceduralRestrictAnalysis {
// The real body, so that the callers know it leaves ecx alone.
__declspec(noinline) bool IsEnabled()
{
    return Ltcg.value && !Fcvtcil.value && CGnodes.value;
}
}
using namespace InterProceduralRestrictAnalysis;
int WpaSymIsRestrict(tagSYM *sym, int user);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bits, unsigned long at);
static __forceinline tagBV *NewSet()
{
    tagBV *bits = BvAllocPbv(POOL_BITS);
    bits->pool = 5;
    return bits;
}

// @ 0x10136ae0 forced frame align pad
void WpaBUCollectAlmostRestrictParams(tagFUNC *func)
{
    tagBV *params = 0;
    tagCALLGRAPHNODE *node = func->symbol->entry;
    unsigned char number;
    if (func->thisSymbol) {
        if (WpaSymIsRestrict(SSGetBESym(func->thisSymbol), 0)) {
            if (IsEnabled() && SymbolRestrictnessPending(func->thisSymbol)) {
                int at = 1;
                tagSYMBOL *function = func->symbol;
                InterProceduralRestrictAnalysis::RestrictnessNode *dependent = Allocate<45, ParameterPreservesRestrictnessNode>(function, at);
                AddRestrictToRestrictDependencyEdge(node, dependent, GetSymbolRestrictnessNode(func->thisSymbol));
            }
            params = NewSet();
            SbvSetBit(params, 1);
        }
        number = 2;
    } else {
        number = 1;
    }
    for (Tuple *param = (Tuple *)Tuple::FindNext(func->graph->first->marker, 0x17)->indirectSym; param; param = param->next) {
        if (WpaSymIsRestrict(param->sym, 0)) {
            tagSYMBOL *symbol = (tagSYMBOL *)param->sym->owner->field_4;
            if (IsEnabled() && SymbolRestrictnessPending(symbol)) {
                int at = number;
                tagSYMBOL *function = func->symbol;
                InterProceduralRestrictAnalysis::RestrictnessNode *dependent = Allocate<45, ParameterPreservesRestrictnessNode>(function, at);
                AddRestrictToRestrictDependencyEdge(node, dependent, GetSymbolRestrictnessNode(symbol));
            }
            if (!params)
                params = NewSet();
            SbvSetBit(params, number);
        }
        number++;
    }
    node->almostRestrictParams = params;
}
