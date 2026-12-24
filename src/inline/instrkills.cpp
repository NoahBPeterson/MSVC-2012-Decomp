// Whether an instruction writes an operand, and whether a value is made of one formal and constants.
#include "inl_b226.h"

// Whether an indirect reference or a call may touch the symbol.
static __forceinline bool Escapes(tagSYM *sym)
{
    if (sym->flags & SYM_ADDRESS_TAKEN)
        return true;
    unsigned char kind = sym->kind;
    return !(kind == 5 || kind == 4 || kind == 3 || kind == 6);
}
static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    if (a->base != b->base)
        return false;
    if (a == b)
        return true;
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// @ 0x100bb710 open 95% other: whole body, not tuned yet: registers and block order
int InstrKills(Tuple *instr, Tuple *leaf)
{
    if (Read_kind(leaf) == KIND_SYM) {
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
                if (Escapes(dst->sym))
                    return 1;
            } else if (dst->kind == KIND_INDIR) {
                return 1;
            }
        }
    }
    return 0;
}

// @ 0x10084600 open 88% other: whole body, not tuned yet: registers and block order
int InlParamBasedLeafHelper(Tuple *leaf, Tuple *where, tagSYM **formal, int *isBased)
{
    *isBased = 0;
    if (IsReg(leaf)) {
        tagSYM *sym = leaf->sym;
        if (sym->kind == 5) {
            if (*formal)
                return *formal == sym;
            *formal = sym;
            *isBased = 1;
            return 1;
        }
        Tuple *def;
        if (IsReg(leaf) && Read_def(sym))
            def = Read_def(sym);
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
            return InlParamBasedLeafHelper(def->src, def, formal, &left) &&
                   InlParamBasedLeafHelper(def->src->next, def, formal, &right);
        }
        }
        return 0;
    }
    if (leaf->kind == KIND_CONST || leaf->kind == KIND_FLOAT) {
        *isBased = 1;
        return 1;
    }
    return 0;
}
