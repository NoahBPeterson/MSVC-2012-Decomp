#include "tuple.h"
#include "context.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

enum TyBaseType { TY_NONE, TY_BASE_MAX = 31 };
enum TyFEAlign { TY_ALIGN };



struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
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
        Tuple *u = uses->list[i].instruction;
        if (u->opcode_u32 != 0x52a || *uses->list[i].link != u->src || u->field_2c_u32 != t->field_2c_u32)
            continue;
        // Move every user before removing the redundant instruction.
        unsigned uid = u->dst->field_14_u32 >> 2;
        for (unsigned j = 0; j < tlsContext.uses[uid].count; ) {
            SsaUse target = tlsContext.uses[uid].list[j];
            SsaRemoveUse(uid, target.link);
            (*target.link)->prev = t->dst;
            SsaAddUse(id, target.link, target.instruction);
            if (tlsContext.uses[uid].list[j].link == target.link)
                ++j;
        }
        PpSsaTupRemove(u);
        break;
    }
    *out = t;
    return 1;
}
