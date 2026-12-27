#include "call_types.h"
enum tagMEMPOOL { GraphPool = 8, AnalysisPool = 18 };
struct tagBV { void *head; unsigned char pool; };
struct tagSBVNEXTPOS { unsigned state[3]; };
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7294;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a0;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e728c;
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvOrWithChange(tagBV *, tagBV *);
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
namespace TypeSystem { tagRICHTYPE *GetTypeWithId(unsigned); }
typedef tagRICHTYPE *(__fastcall *Closure)(tagRICHTYPE *, tagBV *, int);
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *, tagBV *, int);
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *, tagBV *, int);
void ECGGetInvadingTypesFromEgressType(tagRICHTYPE *, tagBV *, Closure);
void ECGGetInvadingTypesFromEntryType(tagRICHTYPE *, tagBV *, Closure);
int ECGInvasionAnalysisIsInvadingCall(Tuple *, tagBV *);
tagRICHTYPE *ECGGetIndirectCallTargetType(Tuple *);
void ECGInitializeExternalOutParameters(tagBV *);
void ECGAddEntryPoint(tagSYMBOL *);

// @ 0x100718d0 forced 0,8,9,1,2,3,4,6,7,5; speed off
int ECGInvasionAnalysisProcessInvadingCall(Tuple *call, tagBV *invading, tagBV *escaping)
{
    if (ECGInvasionAnalysisIsInvadingCall(call, 0)) {
        tagSYMBOL *symbol = Tuple::GetCallFeSym(call);
        tagRICHTYPE *type;
        if (symbol) {
            if (SbvTestAndSetBit(g_103e728c.value, symbol->id))
                return 1;
            type = symbol->type;
        } else {
            type = ECGGetIndirectCallTargetType(call);
        }
        if (type) {
            ECGGetInvadingTypesFromEgressType(type, invading, ECGInvasionAnalysisGetInvadingTypeClosure);
            ECGGetInvadingTypesFromEntryType(type, escaping, ECGInvasionAnalysisGetEscapingTypeClosure);
        }
        return 1;
    }
    return 0;
}

// @ 0x10137af0 forced 0,1,2,3,4,8,9,10,5,6,7
void ECGInvasionRelationClosure(tagBV *invading, tagBV *closure)
{
    SbvOr(closure, invading);
    int changed;
    do {
        changed = 0;
        tagSBVNEXTPOS pos;
        for (unsigned long id = SbvNextEx(closure, &pos); id != ~0ul; id = SbvNextEx(0, &pos)) {
            tagRICHTYPE *type = TypeSystem::GetTypeWithId(id);
            if (type->kind == 8 || type->kind == 6)
                ECGGetInvadingTypesFromEgressType(type, invading, ECGInvasionAnalysisGetInvadingTypeClosure);
            else if (type->related && SbvOrWithChange(closure, type->related))
                changed = 1;
        }
    } while (changed);
}

// @ 0x101a9d90 forced 0,2/1; frame align pad
void ECGAddThrowType(tagFUNC *, tagRICHTYPE *type)
{
    tagBV *types = BvAllocPbv(GraphPool);
    types->pool = GraphPool;
    tagRICHTYPE *escaping = ECGInvasionAnalysisGetEscapingTypeClosure(type, types, 0);
    SbvOr(g_103e7290.value, types);
    if (escaping)
        SbvSetBit(types, escaping->id);
    SbvOr(g_103e7294.value, types);
    SbvFree(types);
}

// @ 0x101360f0 forced 0,2,3,9,4,8,10,11,5,6,7/1; frame align pad
void ECGCompleteEntryPointList()
{
    tagBV *entries = g_103e72a0.value;
    if (!entries) {
        entries = BvAllocPbv(AnalysisPool);
        entries->pool = AnalysisPool;
        g_103e72a0.value = entries;
    }
    ECGInitializeExternalOutParameters(entries);
    // Signed bucket comparison as in mod/symbol_walks.cpp.
    for (tagSYMBOL **bucket = L2Symtab.buckets; (int)bucket < (int)(L2Symtab.buckets + 0x4000); ++bucket)
        for (tagSYMBOL *sym = *bucket; sym; sym = sym->nextL2)
            if (sym->kind == 4 && (sym->flags & 0x8000) && (sym->flags & 0x200))
                ECGAddEntryPoint(sym);
}
