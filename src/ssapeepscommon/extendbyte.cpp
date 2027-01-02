#include "ssause.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"

enum TyBaseType { TY_NONE, TY_BASE_MAX = 31 };



void SsaRemoveUse(unsigned id, Tuple **link);
void PpSsaTupRemove(Tuple *instruction);
void SsaAddUse(unsigned id, Tuple **link, Tuple *instruction);
tagSYM *RegGetSubReg(tagSYM *root, int width, int offset);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int flags);

// @ 0x1019b320 forced 0,1,2,6,7,15,3,4,8,9,10,12,13,14,11,5; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _t$1 edi; reg _dst$1 ebx; reg _i$1 ebx; reg _number$1 edi; reg t431 ecx
int PpSsaExtendByteToWord(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    TupleType wider;                // assigned, not constructed: its value stays in a register over the calls
    wider = TupleType((TyBaseType)dst->type.Base(), 4);
    t->type = wider;
    unsigned number = dst->reg->root->number;
    dst->reg = RegGetSubReg(&tlsContext.registers[number], 32, 0);
    SzoRetypeLeaf(t->dst, wider, 0);

    unsigned id = t->dst->field_14_u32 >> 2;
    SsaDefUses *uses = &tlsContext.uses[id];
    unsigned count = uses->count;
    for (unsigned i = 0; i < count; ++i) {
        Tuple *u = uses->uses[i].instr;
        if (u->opcode_u32 != 0x52a || *uses->uses[i].operand != u->src || u->field_2c_u32 != t->field_2c_u32)
            continue;
        // Move every user before removing the redundant instruction.
        unsigned uid = u->dst->field_14_u32 >> 2;
        for (unsigned j = 0; j < tlsContext.uses[uid].count; ) {
            SsaUse target = tlsContext.uses[uid].uses[j];
            SsaRemoveUse(uid, target.operand);
            (*target.operand)->prev = t->dst;
            SsaAddUse(id, target.operand, target.instr);
            if (tlsContext.uses[uid].uses[j].operand == target.operand)
                ++j;
        }
        PpSsaTupRemove(u);
        break;
    }
    *out = t;
    return 1;
}
