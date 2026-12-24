// Whether an instruction writes an operand, and whether a value is made of one formal and constants.
#include "inl_b226.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The assertion after the read keeps the kind in a register for the compare.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
// Whether an indirect reference or a call may touch the symbol.
static __forceinline bool Escapes(tagSYM *sym)
{
    if (sym->flags & SYM_ADDRESS_TAKEN)
        return true;
    unsigned char kind = sym->kind;
    return !(kind == 5 || kind == 4 || kind == 3 || kind == 6);
}
// The same test for the symbol of a written operand; it asks in another order.
static __forceinline bool DstEscapes(tagSYM *sym)
{
    if (sym->flags & SYM_ADDRESS_TAKEN)
        return true;
    unsigned char kind = sym->kind;
    return !(kind == 4 || kind == 3 || kind == 5 || kind == 6);
}
static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    if (a->base != b->base)
        return false;
    if (a == b)
        return true;
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// @ 0x100bb710 forced 0,1,2,9,23,24,39,41,10,16,22,25,26,28,38,29,36,37,11,12,17,18,19,20,21,3,4,5,6,7,8,27,40,30,31,32,33,34,35/13,14,15
int InstrKills(Tuple *instr, Tuple *leaf)
{
    if (KindOf(leaf) == KIND_SYM) {
        tagSYM *sym = leaf->sym;
        if ((instr->kind == KIND_INTRINSIC || (instr->kind == KIND_CALL && Tuple::QueryCallSideEffect(instr))) &&
            Escapes(sym))
            return 1;
        for (Tuple *dst = instr->dst; dst; dst = dst->next) {
            if (dst->kind == KIND_SYM) {
                if (Overlap(dst->sym, sym))
                    return 1;
            } else if (dst->kind == KIND_INDIR) {
                if (Escapes(sym))
                    return 1;
            }
        }
    } else {
        if (instr->kind == KIND_INTRINSIC || (instr->kind == KIND_CALL && Tuple::QueryCallSideEffect(instr)))
            return 1;
        for (Tuple *dst = instr->dst; dst; dst = dst->next) {
            if (dst->kind == KIND_SYM) {
                if (DstEscapes(dst->sym))
                    return 1;
            } else if (dst->kind == KIND_INDIR) {
                return 1;
            }
        }
    }
    return 0;
}

// @ 0x10084600 forced 0,1,5,6,8,9,11,12,13,16,17,10,19,7,2,4,18,14,15,3; conv ?FindDefSymBBLimited@Tuple@@SIPAV1@PAV1@PAUtagSYM@@PAPAV1@H@Z dead=3
int InlParamBasedLeafHelper(Tuple *leaf, Tuple *where, tagSYM **formal, int *isBased)
{
    unsigned char kind = leaf->kind;
    *isBased = 0;
    if (Kept((1 << kind) & 6)) {
        tagSYM *sym = leaf->sym;
        if (sym->kind == 5) {
            tagSYM *known = *formal;
            _ReadWriteBarrier();                        // `known` in a register: not two compares in memory
            if (known)
                return known == sym;
            *formal = sym;
            *isBased = 1;
            return 1;
        }
        // The cast keeps this mask apart from the one above; the original computes both.
        Tuple *def;
        if (Kept((1 << (char)kind) & 6) && Read_def(Read_sym(leaf)))
            def = Read_def(Read_sym(leaf));
        else
            def = Tuple::FindDefSymBBLimited(where, sym, 0, 0);
        if (!def)
            return 0;
        switch (def->opcode) {
        case 0x510: case 0x515: case 0x516: {
            int based;
            return InlParamBasedLeafHelper(def->src, def, formal, &based);
        }
        case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531: case 0x532: case 0x533: case 0x534: case 0x535:
        case 0x537: {
            int left, right;
            if (!InlParamBasedLeafHelper(def->src, def, formal, &left))
                return 0;
            return InlParamBasedLeafHelper(def->src->next, def, formal, &right) != 0;
        }
        }
        return 0;
    }
    if (kind == KIND_CONST || kind == KIND_FLOAT)
        return 1;
    return 0;
}
