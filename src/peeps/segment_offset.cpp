// Addresses with a constant base: the constant that a move before put into a register goes into the address itself, and
// the address operand becomes one of opcode 0x504 (PpCreateSegOff: segment and offset).
#include "peep_types.h"

enum { OP_MOV = 0x13b, OP_REG = 0x4fb, OP_INDIR = 0x4fe, OP_SEGOFF = 0x504, FIRST_REG = 1, PART_OF_ADDRESS = 0x80 };

extern __declspec(thread) tagSYM *tls_113f4;    // the registers

// The same table through the state's address, as the original reads it for the new temporary.
struct PeepState {
    char field_0[0x113ec];
    tagSYM *regs;                               // 0x113f4 of the thread's block
};
extern __declspec(thread) PeepState tls_8;

CHECKED_READ(sym)

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline Tuple *DstOf(Tuple *t)
{
    __assume(t != 0);
    return t->dst;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline int SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// The __assume keeps the table pointer a value of its own, which decides the order of the instructions.
static __forceinline void SetReg(Tuple *t)
{
    tagSYM *regs = tls_113f4;
    __assume(regs != 0);
    t->reg = RegGetSubReg(&regs[FIRST_REG], SizeOf(t) * 8, 0);
}

// A register for a new temporary of this type.
static __forceinline Tuple *MakeTmp(tagSYM *sym, TupleType type)
{
    int size = type.bits & 0xfff;
    PeepState *state = &tls_8;
    __assume(state != 0);
    return Tuple::MakeReg(OP_REG, type, sym, RegGetSubReg(&state->regs[FIRST_REG], size * 8, 0));
}

// @ 0x10080950 forced 0,2,5,1,3,4,9,10,11,12,13,18,19,20,24,25,26,6,7,8,14,15,16,17,21,22,23,27,28/29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?ReplaceSrcVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=4; speed off; counts entry=1000 fill; reg _def$1 edi; prio _def$1 first; prio _dstKind$1 last
void PpCreateSegOff(Tuple *t)
{
    if (t->opcode != OP_MOV)
        return;
    Tuple *src = t->src;
    if (src->kind == KIND_INDIR) {
        if (src->opcode != OP_INDIR || src->offset)
            return;
        Tuple *base = src->src;
        tagSYM *sym = base->sym->base;
        if (sym->kind != 3 || sym->uses != 1 || sym->defs != 1)
            return;
        Tuple *def = t->prev;
        if (def->opcode != OP_MOV || KindOf(DstOf(def)) != KIND_REG || DstOf(def)->sym != sym ||
            KindOf(SrcOf(def)) != KIND_CONST)
            return;
        Tuple *dst = t->dst;
        tagSYM *dstSym = dst->sym->base;
        unsigned char dstKind = dstSym->kind;
        if (dstKind != 3 && dstKind != 1)
            return;
        if (dst->reg && dstSym->field_20 != FIRST_REG)
            return;
        Tuple *use;
        if (dstKind == 3) {
            if (dstSym->uses != 1 || dstSym->defs != 1)
                return;
            if (!(t->next->flags & 1))
                return;
            use = Tuple::FindSrcSym(t->next, dstSym);
            if (!use)
                return;
        } else {
            use = 0;
        }
        base->operandFlags &= ~PART_OF_ADDRESS;
        Tuple::RemoveSrc(t, base);
        src->src = Tuple::AppendSrc(t, def->src);
        src->src->operandFlags |= PART_OF_ADDRESS;
        src->opcode = MapOpcode(OP_SEGOFF);
        Tuple::Remove(def, 0);
        if (use) {
            SetReg(dst);
            SetReg(use);
        }
        return;
    }
    Tuple *dst = t->dst;
    if (dst->kind == KIND_INDIR) {
        if (dst->opcode != OP_INDIR || dst->offset)
            return;
        Tuple *base = dst->src;
        tagSYM *sym = base->sym->base;
        if (sym->kind != 3 || sym->uses != 1 || sym->defs != 1)
            return;
        Tuple *load = sym->def;
        if (load->opcode != OP_MOV || DstOf(load)->sym != sym || KindOf(SrcOf(load)) != KIND_CONST)
            return;
        base->operandFlags &= ~PART_OF_ADDRESS;
        Tuple::RemoveSrc(t, base);
        Tuple *segment = Tuple::AppendSrc(t, load->src);
        if (Tuple::ReadsVolatile(load->src))
            Tuple::Volatilize(t, 0);
        dst->src = segment;
        segment->operandFlags |= PART_OF_ADDRESS;
        dst->opcode = MapOpcode(OP_SEGOFF);
        Tuple::Remove(load, 0);

        TupleType type = t->type;
        tagSYM *tmp = SymMakeTmpVar(type);
        Tuple *reg = MakeTmp(tmp, type);
        Tuple *mov = Tuple::MakeUnary(OP_MOV, type, reg, src, Tuple::InsertBefore, t);
        if (Tuple::ReadsVolatile(src)) {
            Tuple::Volatilize(mov, 0);
            Tuple::ReplaceSrcVolatile(t, src, 1, reg, 0);
        } else {
            Tuple::ReplaceSrc(t, src, reg);
        }
        tmp->defs = 1;
        tmp->uses = 1;
        tmp->def = mov;
        tmp->use = t;
        PpEliminateMoves(mov);
    }
}
