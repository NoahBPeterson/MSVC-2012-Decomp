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

// @ 0x1019a1c0 open 91% layout: the forwarding arm remains in line and the switch uses an immediate rather than a shared opcode register
int PpSsaSignExtend(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    if (!((1u << (kind & 31)) & 6)) {
        // Keep the two operand class tests separate, as with an asserted accessor.
        __assume(src != 0);
        if (!((1u << (kind & 31)) & 0x60))
            return 0;
    }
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
        *out = t;
        return 1;
    }
    case 0x160:
    case 0x162:
        if ((unsigned short)(def->dst->type.bits & 0xfff) > (unsigned short)(src->type.bits & 0xfff))
            return 0;
        break;
    case 0x28a:
        if (def->src->next->kind != 7 || (((unsigned short)def->dst->type.bits ^ (unsigned short)src->type.bits) & 0xfff))
            return 0;
        break;
    default:
        return 0;
    }

    t->opcode = MapOpcode(t->opcode == 0x15b ? 0x160 : t->opcode == 0x15d ? 0x162 : 0x161);
    *out = t;
    return 1;
}
