// build: ltcg
// Whether two expressions compute the same value.
#include "decls.h"

CHECKED_READ(opcode)
CHECKED_READ(def)

// As in tuple/kind_queries.cpp. It stands here because the whole-program link knows that it leaves edx alone.
__declspec(noinline) unsigned char Tuple::IsOpcodeSignSensitive(unsigned long op)
{
    switch (op) {
    case 0x514:
    case 0x534: case 0x535: case 0x536: case 0x537:
    case 0x53d:
    case 0x541: case 0x542: case 0x543: case 0x544:
        return 1;
    default:
        return 0;
    }
}

static __forceinline int Has(Tuple *t)
{
    if (t)
        return 1;
    return 0;
}

static __forceinline unsigned short Size(Tuple *t)
{
    __assume(t != 0);
    return (unsigned short)t->type.bits & 0xfff;
}

// IsKind of decls.h with an assertion between the read and the shift: the original reads the kind once for several tests
// and shifts anew for each.
static __forceinline int IsKindOf(Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1017be00 forced 0,12,1,2,3,4,5,6,7,8,9,10,11,14,16,17,18,19,20,21,22,25,26,27,28,29,30,33,36,47,48,50,51,55,52,53,59,61,37,38,39,40,41,42,43,45,46,54,15,34,35~,56,58,13,60,31,32~,57/23,24,44,49; reg t658 ecx
int SsaCmpTupleTrees(Tuple *a, Tuple *b)
{
    if (a == b)
        return 1;
    if (!a || !b)
        return 0;
    if (a->opcode != b->opcode)
        return 0;
    if (IsKindOf(a, 0xffe)) {
        if (!IsKindOf(b, 0xffe))
            return 0;
        if (a->kind != b->kind)
            return 0;
        if (IsKindOf(a, 6) && Read_def(a->sym) && IsKindOf(b, 6) && Read_def(b->sym))
            return SsaCmpTupleTrees(Read_def(a->sym), Read_def(b->sym));
        if (!IsKindOf(a, 0x60))
            return SsaCmpOpLeafs(a, b);
        if (!a->type.IsCompatibleWith(b->type))
            return 0;
        if (Tuple::CmpMemRefFields(a, b))
            return 0;
        Tuple *baseA = a->src, *baseB = b->src;
        Tuple *indexA = a->dst, *indexB = b->dst;
        if (Has(baseA) ^ Has(baseB))
            return 0;
        if (Has(indexA) ^ Has(indexB))
            return 0;
        if (baseA && !SsaCmpTupleTrees(baseA, baseB))
            return 0;
        if (indexA && !SsaCmpTupleTrees(indexA, indexB))
            return 0;
        return 1;
    }
    if (IsKindOf(b, 0xffe))
        return 0;
    if (a->opcode_u32 != 0x514 && a->opcode_u32 != 0x510 && (a->opcode_u32 <= 0x52b || a->opcode_u32 > 0x52e))
        return 0;
    TupleType type = b->type;
    if (a->type.bits != type.bits) {
        if (Tuple::IsOpcodeSignSensitive(a->opcode_u32))
            return 0;
        if (!a->type.IsCompatibleWith(type))
            return 0;
    }
    if (Read_opcode(a) == 0x514) {
        if (Size(a) > Size(a->src) &&
            a->src->type.bits != b->src->type.bits)
            return 0;
    }
    Tuple *dstA = a->dst, *dstB = b->dst;
    while (dstA && dstB) {
        if (((1 << dstA->kind) & 6) && dstA->sym->def && ((1 << dstB->kind) & 6) && dstB->sym->def) {
            if (dstA->kind != dstB->kind)
                return 0;
            if (!dstA->type.IsCompatibleWith(dstB->type))
                return 0;
        } else if (!SsaCmpOpLeafs(dstA, dstB)) {
            return 0;
        }
        dstA = dstA->next;
        dstB = dstB->next;
    }
    if (dstA || dstB)
        return 0;
    Tuple *srcA = a->src, *srcB = b->src;
    while (srcA && srcB) {
        if (!SsaCmpTupleTrees(srcA, srcB))
            return 0;
        srcA = srcA->next;
        srcB = srcB->next;
    }
    if (srcA || srcB)
        return 0;
    return 1;
}
