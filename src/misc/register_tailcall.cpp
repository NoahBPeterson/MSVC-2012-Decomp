// build: ltcg /Ob1
// The registers a tail call kills.
#include "flowblocks.h"
#include "bottomup.h"
#include "context.h"

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
// Whether real values may be written (gs/realvalue.cpp), here so the linked build sees it does not use `this`.
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tlsContext.tls_dd00 == 0;
}

struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { RegPool = 5 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);

struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation info;
};
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;
};
struct RegisterInfo {
    char field_0[0x20];
    unsigned long number;
};
struct tagSYM {
    char field_0[12];
    RegisterInfo *reg;
};

int MscCanCollectInterProcRegInfo(tagFUNC *);

// The body from register_collection.cpp (0x1016d970): it does not use its last parameter, and c2 sees that in the link.
__declspec(noinline) void MscCollectRegsKilledByInstr(Tuple *instr, tagFUNC *func, tagBV *regs, int *)
{
    if (instr->kind == 14 && instr->src->kind == 4 &&
        (tagSYMBOL *)instr->src->field_24 == func->symbol)
        return;
    for (Tuple *dst = instr->dst; dst; dst = dst->next) {
        switch (dst->kind) {
        case 1:
            SbvSetBit(regs, dst->reg->reg->number);
            break;
        case 10:
            SbvOr(regs, (tagBV *)dst->field_24);
            break;
        }
    }
}

// @ 0x1016d460 forced 0,5,1,2,3,4; shrinkwrap off
void MscCollectRegsKilledByTailcall(Tuple *call, tagFUNC *func)
{
    if (!MscCanCollectInterProcRegInfo(func))
        return;
    tagSYMBOL *symbol = func->symbol;
    tagCALLGRAPHNODE *node = symbol->node;
    if (!node->info.get_ipKilledRegsBv()) {
        tagBV *regs = BvAllocPbv(RegPool);
        regs->pool = RegPool;
        symbol->node->info.set_ipKilledRegsBv(regs);
    }
    int status;
    tagCALLGRAPHNODE *node2 = symbol->node;
    MscCollectRegsKilledByInstr(call, func, node2->info.get_ipKilledRegsBv(), &status);
}
