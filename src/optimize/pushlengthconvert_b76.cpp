// build: ltcg
// Moves a length-changing convert below the operation it converts.
#include "context.h"
#include "tuple.h"
#include "symbol.h"
enum tagMEMPOOL { Pool0, MEMPOOL_ONE, POOL_TWO };

// The type of a value of the given base type and size in bytes.
static __forceinline TupleType MakeTupleType(unsigned base, unsigned size)
{
    // The field first and the assertion after it: c2 then widens the size in the register of the result.
    unsigned field = (base & 0x1f) << 12;
    __assume(size <= 8);
    return TupleType((size & 0xfff) | field);
}

Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
void OptChangeDstType(Tuple *t, TupleType type);

enum {
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OP_CONDSET = 0x552,
};

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)

#define TREE_CHANGED (tlsContext.changed)

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return ((a.bits ^ b.bits) & 0x1ffff) == 0;
}

// @ 0x10170d30 forced 0,37,1,2,3,4,5,6,7,18,19,20,21,22,23,24,27,28,29,31,32,33,34,35,36,8,9,10,15,16,17,11,12,13,14,25,26,30~; frame align pad; prio _next$1 last; reg _c$1 esi; reg s524 eax
Tuple *__fastcall OptPushLengthConvert(Tuple *t, Tuple *parent, int force)
{
    if (t->opcode_u32 != OPCONVERT)
        return t;
    TupleType srcType = t->src->type;
    TupleType type = t->type;
    unsigned short srcSize = srcType.bits & 0xfff;
    unsigned short dstSize = type.bits & 0xfff;
    if (dstSize <= srcSize)
        return t;
    unsigned srcBase = srcType.BaseType();
    if (!((1 << srcBase) & 0x1e))
        return t;
    unsigned dstBase = type.BaseType();
    if (!((1 << dstBase) & 0x1e) || dstSize > 8)
        return t;
    TupleType newType = MakeTupleType(srcBase, dstSize);
    switch (t->src->opcode_u32) {
    case OPNEG:
    case OPADD:
    case OPADD + 1:
    case OPMUL:
        if (!force)
            return t;
        if (srcBase != 1)
            return t;
        if (dstBase != srcBase)
            return t;
        if (srcSize != 4)
            return t;
        if (t->src->field_38 & 1)
            return t;
        break;
    case OPAND:
    case OPOR:
    case OPXOR:
        break;
    case OPSHR:
        if (srcBase == 1 && dstBase == 2)
            return t;
        break;
    case OP_CONDSET: {
        Tuple *a = t->src->src->next;
        if (a->kind != 7 || a->next->kind != 7)
            return t;
        break;
    }
    default:
        return t;
    }
    if (dstSize == 2)
        return t;
    t = OptLiftSrc(t, parent);
    Tuple *dst = t->dst;
    t->type = newType;
    OptChangeDstType(dst, newType);
    Tuple *instr = t;
    if (!TupleType::EquivType(newType, type)) {
        t = OptInsertConvert(instr, parent, type);
        if (!IS_LEAF(t)) {
            Tuple::DetachInstrMemRefRegs(t);
            t->field_24b = 2;
        }
    }
    Tuple *next;
    for (Tuple *s = instr->src; s; s = next) {
        next = s->next;
        if (instr->opcode_u32 == OP_CONDSET && s == instr->src)
            continue;
        Tuple *c = OptInsertConvert(s, instr, newType);
        if (!IS_LEAF(c)) {
            Tuple::DetachInstrMemRefRegs(c);
            c->field_24b = 2;
        }
    }
    TREE_CHANGED = 1;
    return t;
}
