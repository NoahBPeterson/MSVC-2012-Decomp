// build: /Ob1
#include "symbol.h"
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x48];
    tagBV *liveIn;
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
int PtInlCodeMotionCandTree(Tuple *, unsigned long *);
int PtInlRedefdTree(Tuple *, tagBV *);

static __forceinline bool Overlap(tagSYM *sym, tagSYM *other)
{
    return other == sym || (other->offset < sym->offset + sym->size &&
                            sym->offset < other->offset + other->size);
}

// @ 0x101b2f20 forced 0,6,7,1,2,8,10,5,9/3,4
int PtInlArgNeededAtEntry(tagBLOCK *block, tagSYM *arg)
{
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(block->liveIn, &pos); key != ~0UL;
         key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        if (sym->equiv == arg->equiv && Overlap(arg, sym))
            return 1;
    }
    return 0;
}

// @ 0x1017d270 forced 0,13,14,1,2,3,11,4,5,9,10,12,6,7,8
int PtInlCodeMotionCand(Tuple *expr)
{
    unsigned long count = 0;
    if (!(expr->flags & TUPLE_IS_INSTR) || expr->kind == 0xe || expr->kind == 0x12)
        return 0;
    for (Tuple *dst = expr->dst; dst; dst = dst->next) {
        if (dst->kind != 2)
            return 0;
        tagSYM *sym = dst->sym;
        if (sym->kind != 4 && sym->kind != 5 && sym->kind != 3 && sym->kind != 6)
            return 0;
        if (sym->definition)
            return 0;
    }
    return PtInlCodeMotionCandTree(expr, &count) != 0;
}

static __forceinline bool Conflicts(Tuple *expr, tagBV *set)
{
    if (expr->kind == 0xe || expr->kind == 0x12)
        return true;
    for (Tuple *dst = expr->dst; dst; dst = dst->next) {
        tagSYM *sym = dst->sym;
        for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
            if (Overlap(sym, p) && SbvTestBit(set, p->key))
                return true;
    }
    return false;
}

// @ 0x1017dd10 forced 0,1,2,3,9,4,7,8,10,11,12,14,13,5,6~
int PtInlRedefdExpr(Tuple *expr, tagBV *defs)
{
    if (Conflicts(expr, defs))
        return 1;
    return PtInlRedefdTree(expr, defs);
}

// @ 0x1017dc90 forced 0,1,2,3,9,4,7,8,10,11,12,14,13,5,6~
int PtInlMovableExpr(Tuple *expr, tagBV *defs, tagBV *uses)
{
    if (Conflicts(expr, uses))
        return 0;
    return !PtInlRedefdExpr(expr, defs);
}
