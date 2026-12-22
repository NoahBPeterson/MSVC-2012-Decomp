#include "tuple.h"
#include "accessors.h"

CHECKED_READ(intrinNum)

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;
};
int SduTreeQuerySideEffect(Tuple *);

static __forceinline bool HasDefinition(Tuple *operand)
{
    return ((1u << operand->kind) & 6) && operand->sym->definition;
}

// @ 0x100b9d40 forced 0,1,2,5,16,17,10,13,14,11,12,3,4,6,7,8,9,15; speed off; reg t227 ecx; reg s6 edx; spill t233
int SduTreeQuerySideEffect2(Tuple *t)
{
    if ((1u << t->kind) & 0xffe) {
        if (HasDefinition(t))
            return SduTreeQuerySideEffect(t->sym->definition);
        if (t->kind == 6 && t->src && HasDefinition(t->src))
            return SduTreeQuerySideEffect(t->src->sym->definition);
    } else {
        for (Tuple *src = t->src; src; src = src->next)
            if (SduTreeQuerySideEffect2(src))
                return 1;
    }
    return 0;
}

// @ 0x101a72e0 forced 0,2,6,7,9,14,15,10,13,3,4,5,17,18,19,11,12,16,1,8; speed off; reg t201 ecx; spill t204
int SduTreeHasSideEffect(Tuple *t)
{
    if (!t)
        return 0;
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (dst->kind != KIND_REG || dst->reg->kind != 3)
            return 1;
    for (Tuple *src = t->src; src; src = src->next)
        if (HasDefinition(src) && SduTreeHasSideEffect(src->sym->definition))
            return 1;
    return Tuple::QuerySideEffectHelper(t, 1);
}

// @ 0x1005fd20 forced 0,8,13,9,10,11,12,1,3,4,5,7,2,6,14; reg t193 ecx; reg t194 eax
int SduHasMballo(Tuple *t, int depth)
{
    if (t->kind == 0x12 && Read_intrinNum(t) == 0xdf)
        ++depth;
    if (t->kind == 0x12 && Read_intrinNum(t) == 0xde) {
        if (!depth)
            return 1;
        --depth;
    }
    for (Tuple *src = t->src; src; src = src->next)
        if (HasDefinition(src) && SduHasMballo(src->sym->definition, depth))
            return 1;
    return 0;
}

// The masks in a local, returned by value, keep the full-width `and`s of this original (docs/codegen.md); HasDefinition
// above gives the `test` that its other users' originals have.
static __forceinline int regKindMaskKept(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int leafKindMaskKept(unsigned kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10184cf0 open 92% other: the switch comes out as a range check (mov al, cl; cmp al, 1; je; sub al, 0xa; cmp al, 1; jbe) where the original compares 0xb, 0xa and 1 one by one, and this build has no frame (speed on gives the frame)
int SduCheckSafeToRemove(Tuple *t, Tuple *skip)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (skip && dst == skip)
            continue;
        // A switch, not a chain of comparisons: written as comparisons the compiler sees that the kind is KIND_REG
        // below and folds the kind mask of the definition test away, which the original keeps. It lowers this switch
        // with a range check (sub al, 0xa; cmp al, 1; jbe) where the original compares 0xb, 0xa and 1 one by one.
        switch (dst->kind) {
        case KIND_PAS:
        case 0xa:
            continue;
        case KIND_REG:
            if (dst->sym->kind == dst->kind)
                continue;
            break;
        default:
            return 0;
        }
        if (!skip || !(regKindMaskKept(dst) && dst->sym->definition)
            || Tuple::FindUseSym(t, dst->sym, 0)->opcode != 0x577)
            return 0;
    }
    return 1;
}
