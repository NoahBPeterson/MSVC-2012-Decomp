#include "context.h"
extern const unsigned long RegAttrib[];

struct tagSYM {
    char pad[8];
    unsigned char kind;              // +8
    char pad2[0x17];
    unsigned number;                 // +0x20
    char pad3[0x40];
};

struct SsaDefUses {
    int count;                       // +0
    int field_4;
    int field_8;
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    unsigned char kind;              // 0x0c
    char pad[3];
    unsigned type;                   // 0x10
    unsigned field_14;               // 0x14: the SSA definition number above two flag bits
    Tuple *ud_link;                  // 0x18
    char pad2[0xc];
    tagSYM *reg;                     // 0x28
    char pad3[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *reg);
    static void RemoveDst(Tuple *t, Tuple *dst);
};

unsigned long MapOpcode(unsigned long op);
int PpSsaNotUseCarryOverflow(Tuple *t, Tuple *interf, int flag);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10196500 forced 0,2,3,4,5,6,7,8,9,10,14,15,11,12,13,1~; frame align pad; conv ?PpSsaNotUseCarryOverflow@@YIHPAVTuple@@0H@Z dead=0; cse L3#5 off; cse L3#4 off
int PpSsaSubToCmp(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!LeafKind(dst) && !MemRefKind(dst))
        return 0;
    if (dst->kind == 1 && dst->reg && dst->reg->kind == 1 && (RegAttrib[dst->reg->number] & 4))
        return 0;
    if (!dst->ud_link)
        return 0;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    if (tlsContext.uses[dst->field_14 >> 2].count)
        return 0;
    if (dst->reg->number == 5)
        return 0;
    Tuple *carry = Tuple::FindDstRegInterf(t, &tlsContext.registers[353]);
    if (!PpSsaNotUseCarryOverflow(t, carry, 0))
        return 0;
    t->opcode = MapOpcode(0x32);
    SsaRemoveAllUses(t);
    Tuple::RemoveDst(t, dst);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
