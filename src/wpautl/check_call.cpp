#include "symbol.h"
#include "tuple.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, NoCodeGenPass;
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned typeInfo;
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)
int MscNumFormalParameters(tagSYMBOL *);
int MscNumActualParameters(Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x100d03a0 forced 0,2,3,8,9,10,11,13,15,17,18,16,4,7,12~,14~,5,6,1
tagCALLGRAPHNODE *WpaChkCallCG(Tuple *call)
{
    if (!Ltcg.value)
        return 0;
    Tuple *target = call->src;
    tagSYMBOL *sym;
    if (target->kind == 4) {
        sym = (tagSYMBOL *)target->sym;
    } else {
        unsigned mask = (1u << target->kind) & 0x1e;
        __assume(mask <= 0x1e);
        if (mask) {
            sym = target->sym->base->symbol;
            if (!sym || !(sym->typeInfo & 0x400))
                sym = 0;
        } else
            sym = 0;
    }
    _ReadWriteBarrier(); // Keep the null test shared by direct and indirect targets.
    if (!sym || sym->kind != 4 || !(sym->typeInfo & 0x8000))
        return 0;
    unsigned kind = (sym->typeInfo >> 5) & 15;
    if (kind != 5 && kind != 3)
        return 0;
    if (!NoCodeGenPass.value) {
        int formal = MscNumFormalParameters(sym);
        if (MscNumActualParameters(call) != formal)
            return 0;
    }
    return sym->entry;
}
