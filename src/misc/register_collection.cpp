// build: /Ob1
#include "bitvector.h"
#include "flowblocks.h"
#include "bottomup.h"

enum tagMEMPOOL { RegPool = 5 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvSetBit(tagBV *, unsigned long);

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

// @ 0x1016d9d0 forced 0,2,3,4,5,6,8,9,10,7,1
int MscParamIsDead(Tuple *call, int index)
{
    if (index >= 32)
        return 0;
    tagSYMBOL *sym = Tuple::GetCallFeSym(call);
    if (sym && sym->kind == 4 && (sym->flags3b & 0x8000)) {
        // Holding sym->node in a local before each member call keeps lea ecx, [ecx + 0x50] instead of add.
        tagCALLGRAPHNODE *node = sym->node;
        if (node->info.get_deadParamMap() & 1) {
            tagCALLGRAPHNODE *node2 = sym->node;
            if (!(node2->info.get_deadParamMap() & (1u << index)))
                return 1;
        }
    }
    return 0;
}

// @ 0x1016d570 forced 0,1,2,3,4,5,6,7,8,10,11,9
int MscCanCollectInterProcRegInfo(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    if ((func->flags & 0x80000) || !sym->node || (sym->flags3b & 0x200))
        return 0;
    if ((sym->flags3b & 0x8000) && (sym->flags20 & 0x2000))
        return 0;
    if (func->flags & 0x4800000)
        return 0;
    if ((sym->flags3b & 0x1e0) == 0xa0 && (sym->flags20 & 0x20) && sym->details->field_62 == 2)
        return 0;
    return 1;
}

// @ 0x1016d970 forced 0,1,3,9,4,7,8,5,6,10,2; frame align pad
void MscCollectRegsKilledByInstr(Tuple *instr, tagFUNC *func, tagBV *regs, int *)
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

tagBV *MscCollectUsedRegs(tagFUNC *func, int *status);
