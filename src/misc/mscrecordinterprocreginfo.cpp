// build: ltcg /Ob1
#include "flowblocks.h"
#include "bottomup.h"

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern __declspec(thread) int tls_dd00;
// Whether real values may be written (gs/realvalue.cpp), here so the linked build sees it writes no memory.
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tls_dd00 == 0;
}
struct tagBV {
    void *head;
    unsigned char pool;
};
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);

struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation info;
};
struct SymbolDetails {
    char field_0[0x62];
    unsigned char field_62;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[12];
    SymbolDetails *details;
    char field_10[0x10];
    unsigned flags20;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned flags3b;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct RegisterInfo {
    char field_0[0x20];
    unsigned long number;
};
struct tagSYM {
    char field_0[12];
    RegisterInfo *reg;
};

int MscCanCollectInterProcRegInfo(tagFUNC *func);


tagBV *MscCollectUsedRegs(tagFUNC *func, int *status);

// @ 0x1016d510 forced 0,5,1,3,4,2; conv ?MscCollectUsedRegs@@YIPAUtagBV@@PAUtagFUNC@@PAH@Z dead=1; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; frame align pad
void MscRecordInterProcRegInfo(tagFUNC *func)
{
    if (!MscCanCollectInterProcRegInfo(func))
        return;
    tagSYMBOL *sym = func->symbol;
    int status;
    tagBV *regs = MscCollectUsedRegs(func, &status);
    if (sym->node->info.get_ipKilledRegsBv()) {
        SbvOr(sym->node->info.get_ipKilledRegsBv(), regs);
        SbvFree(regs);
    } else {
        sym->node->info.set_ipKilledRegsBv(regs);
    }
}
