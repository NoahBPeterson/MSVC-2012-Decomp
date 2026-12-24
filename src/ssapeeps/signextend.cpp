#include "tuple.h"

extern const unsigned long RegAttrib[];

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
};

unsigned long MapOpcode(unsigned long op);
Tuple *PpSsaFindDef(Tuple *use, Tuple **operand);
int PpDstUse(Tuple *src, Tuple *def);
int PpCanPropagateForward(Tuple *src, Tuple *def, Tuple *use);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);

// The mask stays a value of its own (`and`, not `test`) in the original.
static __forceinline int IsKind(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    __assume(kind < 32);
    return mask;
}

// What the extension of an already extended (or loaded) value becomes.
static __forceinline void MapExtension(Tuple *t)
{
    t->opcode = MapOpcode(t->opcode == 0x15b ? 0x160 : t->opcode == 0x15d ? 0x162 : 0x161);
}

// @ 0x1019a1c0 forced 0,2,3,4,5,6,7,8,9,10,11,27,28,1~,15,16,17,19,20,26,12,13,14,18/21,22,23,24,25; frame align pad; cse L4#2 off; cse L4#1 off; reg _def$1 ebx
int PpSsaSignExtend(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    if (!IsKind(kind, 6) && !IsKind(kind, 0x60))
        return 0;
    if (kind == KIND_REG && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return 0;
    if (!src->ud_link)
        return 0;

    Tuple *operand;
    Tuple *def = PpSsaFindDef(src, &operand);
    switch (def->opcode) {
    case 0x15b:
    case 0x15d: {
        if (((unsigned short)def->dst->type.bits ^ (unsigned short)src->type.bits) & 0xfff)
            return 0;
        Tuple *value = def->src;
        if (value->kind != KIND_REG || PpDstUse(value, def) ||
            !PpCanPropagateForward(value, def, t))
            return 0;
        t->opcode = MapOpcode(def->opcode);
        SsaRemoveAllUses(t);
        Tuple::RemoveSrc(t, t->src);
        Tuple::PrependSrc(t, def->src);
        SsaAddAllUses(t);
        break;
    }
    case 0x160:
    case 0x162:
        if ((unsigned short)(def->dst->type.bits & 0xfff) > (unsigned short)(src->type.bits & 0xfff))
            return 0;
        MapExtension(t);
        break;
    case 0x28a:
        if (def->src->next->kind != 7 || (((unsigned short)def->dst->type.bits ^ (unsigned short)src->type.bits) & 0xfff))
            return 0;
        MapExtension(t);
        break;
    default:
        return 0;
    }
    *out = t;
    return 1;
}
