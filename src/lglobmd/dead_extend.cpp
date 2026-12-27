#include "context.h"
enum TyBaseType {};
enum TyFEAlign {};
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM {
    char field_0[12];
    int id;
};
class Tuple {
public:
    char field_0[8];
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned def;
    char field_18[0x10];
    tagSYM *reg;
    int field_2c;
    Tuple *src, *dst;
};
struct Use {
    Use *next;
    int field_4;
    Tuple *instr;
};
unsigned LgoGetDstHighDead(Tuple *);
unsigned long MapOpcode(unsigned long);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// @ 0x101996f0 forced 0,1,3,4,2,15,5,6,7,11,14,10,12,13,8,9~; reg dst ebx; reg worthIt edi
int LmdDeadExtendToMoveWorthIt(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (dst->kind == 1 && src->kind != 1)
        return 0;
    if (src->type.size() < 4 && src->reg->id != dst->reg->id)
        return 0;
    int worthIt = 0;
    unsigned count = 0;
    Use *use = ((Use **&)tlsContext.chains)[dst->def >> 2];
    if (use) {
        do {
            if (t->opcode != use->instr->opcode)
                return 1;
            ++count;
            use = use->next;
        } while (use);
        if (count <= 1)
            worthIt = 1;
    } else {
        worthIt = 1;
    }
    return worthIt;
}

// @ 0x10199430 forced 0,3,1,2; prio base first; prio size first; reg base eax; reg size ecx; speed off
void LmdTryDeadExtendOpt(Tuple *t, unsigned width)
{
    if (LgoGetDstHighDead(t->dst) < 64 - width)
        return;
    if (LmdDeadExtendToMoveWorthIt(t)) {
        t->opcode = MapOpcode(0x13b);
        unsigned short size = t->src->type.size();
        TyBaseType base = TyBaseType((t->type.bits >> 12) & 31);
        t->type = TupleType(base, size, TyFEAlign(size));
        SzoRetypeLeaf(t->dst, t->type, 0);
    }
}
