#include "tuple.h"
enum tagMEMPOOL { GraphPool = 18 };
struct tagBV { void *first; unsigned char pool; };
struct tagRICHTYPE;
struct Argument {
    int kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Argument *arguments;
    int hasThis;
};
#pragma pack(pop)
struct FunctionType { char field_0[16]; Signature *signature; };
struct Callee {
    char field_0[0x28];
    unsigned long id;
    int field_2c;
    FunctionType *type;
    char field_34[0x18];
    unsigned char flags;
};
struct tagVirtualCalleeMapEntry {
    int field_0[2];
    Callee *callee;
    int field_c[3];
};
struct tagCALLGRAPHNODE {
    char field_0[0xf4];
    unsigned short first;
    tagVirtualCalleeMapEntry *entries;
};
struct tagRICHTYPE {
    char field_0[0x24];
    unsigned complexity;
    tagBV *invading;
};
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlledBase {
public:
    const T operator+=(T);
};
template <class T, class Validation> class AccessControlled : public AccessControlledBase<T, Validation> { public: T value; };
extern AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e72a8;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e728c;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
tagRICHTYPE *ECGGetBaseAggregateType(tagVirtualCalleeMapEntry &);
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *, tagBV *, int);
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);

static __forceinline unsigned char CalleeFlags(Callee *callee)
{
    _ReadWriteBarrier(); // The second flag is read separately.
    return callee->flags;
}

// @ 0x10190400 forced 0,1,2,3,17,4,5,11,6,10,12,13,7,9,14,15,16,8~; conv ??Y?$AccessControlledBase@_KVValidateNoWorkerWrite@@@@QAE?B_K_K@Z dead=0; reg sig eax; reg t295 ecx; reg t298 eax
tagBV *ECGInvasionAnalysisProcessVirtualCall(Tuple *call, tagCALLGRAPHNODE *node)
{
    int index = (unsigned short)call->field_4c;
    tagVirtualCalleeMapEntry &entry = node->entries[index - node->first];
    Callee *callee = entry.callee;
    tagBV *types = 0;
    if (callee)
        g_103e72a8 += ECGGetBaseAggregateType(entry)->complexity;
    if (callee && !SbvTestAndSetBit(g_103e728c.value, callee->id) &&
        (!(callee->flags & 8) || !(CalleeFlags(callee) & 1))) {
        types = BvAllocPbv(GraphPool);
        types->pool = GraphPool;
        Signature *sig = callee->type->signature;
        Argument *arg = sig->arguments;
        if (sig->hasThis == 1) {
            tagRICHTYPE *type = arg->type;
            arg = arg->next;
            ECGInvasionAnalysisGetInvadingTypeClosure(type, types, 1);
        }
        for (; arg; arg = arg->next) {
            if (arg->kind && (arg->kind > 3 || arg->kind <= 1))
                ECGInvasionAnalysisGetInvadingTypeClosure(arg->type, types, 0);
        }
        if (!types->first) {
            SbvFree(types);
            types = 0;
        } else {
            tagRICHTYPE *base = ECGGetBaseAggregateType(entry);
            tagBV *previous = base->invading;
            if (previous) {
                SbvOr(previous, types);
                SbvFree(types);
                types = base->invading;
            } else
                base->invading = types;
        }
    }
    return types;
}
