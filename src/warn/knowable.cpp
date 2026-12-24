#include "analysis_types.h"

struct IntegerLiteral {
    char field_0[0x28];
    __int64 value;
};

static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << t->kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// The first mask of WrnKnowableValueAnalysis takes the kind and the second the operand: so the two shift the seed
// separately, as their original does, and share the load of the kind.
static __forceinline unsigned kindOfMask(unsigned char kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// The tuple before `at` that writes sym: the block's label when there is none, 0 when an operand reads sym first.
// The caller tests the result once more, as the original does after a hit, so the search has to be a helper.
static __forceinline Tuple *findDef(Tuple *at, tagSYM *sym)
{
    for (at = at->prev; at && at->kind != KIND_LABEL; at = at->prev) {
        if (!(at->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *dst = at->dst;
        while (dst && (!kindMask(dst, 0x1e) || dst->sym != sym))
            dst = dst->next;
        if (dst)
            return at;
        for (Tuple *src = at->src; src; src = src->next)
            if (src->kind == 3 && src->sym == sym)
                return 0;
    }
    return at;
}

// @ 0x101029b0 forced 0,1,5,6,7,8,9,10,11,12,23,24,25,32,33,26,27,19,28,29,30,31,36,34,20,21,22,14,15,16,37,17,18,3,2,4,13,35~; counts entry=1000 v@1=1:100 bi@1.0=0:0:0 fill; speed off; headmerge L8#1 off; reg _src$1 ecx; order 11 2 < 1
int WrnKnowableValueAnalysis(Tuple *value, Tuple *at, __int64 &result, unsigned depth)
{
    do {
        unsigned char kind = value->kind;
        if (kind == 7) {
            result = ((IntegerLiteral *)value)->value;
            return 1;
        }
        if (!depth)
            return 0;
        if (kindOfMask(kind, 6) && value->sym->definition) {
            at = value->sym->definition;
        } else {
            if (!kindMask(value, 0x1e))
                return 0;
            tagSYM *sym = value->sym;
            Tuple *def = findDef(at, sym);
            if (!def || def->kind == KIND_LABEL)
                return 0;
            at = def;
        }
        if (!at || !(at->flags & TUPLE_IS_INSTR))
            return 0;
        switch (at->opcode) {
        case 0x510: case 0x514:
            value = at->src;
            --depth;
            break;
        default:
            return 0;
        }
    } while (true);
}
