// Turning a test of one shifted bit into a bit test.
#include "peep_types.h"

struct ThreadState { char field_0[0xdcec]; int field_dcec; };
extern __declspec(thread) char tls_8[];

static __forceinline bool IsNotRegClass(Tuple *t, int kind)
{
    return t->kind == KIND_REG && (!t->reg || t->reg->kind != kind);
}

// `x & (1 << n)` compared with zero: use the bit test, and the carry flag in the user of the comparison.
// @ 0x10080fb0 open 88% other: rewritten from the listing, being refined
int PpGenBitTest(Tuple *t, Tuple **next)
{
    Tuple *user = Tuple::FindUseSym(t, t->dst->sym, 0);
    unsigned char condition = CCPTupCondcode(user);
    if (condition != 1 && condition != 2)
        return 0;
    Tuple *src = t->src;
    unsigned char kind = src->next->kind;
    __assume(kind <= 0x1f);
    if (kind != KIND_CONST)
        return 0;
    if (src->next->Value() != 0) {
        __int64 value = src->next->Value();
        if (!(value > 0 && (value & (value - 1)) == 0))
            return 0;
    }
    if (!IsRegOrSym(src->kind) || src->type.Size() == 1)
        return 0;
    TupleType type = src->type;
    if (src->sym->defs != 2 || src->sym->uses != 2)
        return 0;
    Tuple *def = Tuple::FindDef(t, src, 0);
    if (def->opcode != 0xa)
        return 0;
    Tuple *shiftDef = 0;
    int count = 0;
    kind = def->src->next->kind;
    __assume(kind <= 0x1f);
    if (kind == KIND_CONST)
        return 0;
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    if (!state->field_dcec || FWvmSafe)
        return 0;

    Tuple *sequence[13];
    Tuple *tested;
    Tuple *number = PpIs1ShiftLeft(def, def->src, &shiftDef, sequence, &count);
    if (!number) {
        number = PpIs1ShiftLeft(def, def->src->next, &shiftDef, sequence, &count);
        if (!number)
            return 0;
        tested = def->src;
    } else {
        tested = def->src->next;
    }
    if (!IsRegOrSym(tested->kind) && !IsMemRef(tested->kind))
        return 0;
    if (number->type.Size() > type.Size())
        return 0;
    if (t->src->next->Value() != 0)
        return 0;

    switch (condition) {
    case 1:
        condition = 0xa;
        break;
    default:
        condition = 7;
        break;
    }
    CCPChangeCC(user, condition);
    t->opcode = MapOpcode(0x12);

    Tuple *bit = LoMakeTmpVarReg(type);
    tagSYM *bitSym = bit->sym;
    bitSym->uses = 1;
    bitSym->defs = 1;
    unsigned long opcode;
    if (type.IsCompatibleWith(number->type))
        opcode = 0x13b;
    else if (number->type.Size() == 1)
        opcode = 0x160;
    else
        opcode = 0x161 + (number->type.Size() == 2);
    Tuple *move = Tuple::MakeUnary(opcode, type, bit, number, Tuple::InsertAfter, shiftDef);
    if (Tuple::ReadsVolatile(number))
        Tuple::Volatilize(move, 0);
    bitSym->def = move;
    bitSym->use = t;

    if (!IsNotRegClass(tested, 1) || !IsNotRegClass(tested, 2)) {
        Tuple *copy = LoMakeTmpVarReg(type);
        tagSYM *copySym = copy->sym;
        copySym->uses = 1;
        copySym->defs = 1;
        move = Tuple::MakeUnary(0x13b, type, copy, tested, Tuple::InsertBefore, def);
        if (Tuple::ReadsVolatile(tested))
            Tuple::Volatilize(move, 0);
        copySym->use = t;
        copySym->def = move;
        tested = copy;
    }
    Tuple::ReplaceSrcMemOpt(t, t->src, tested);
    Tuple::ReplaceSrc(t, t->src->next, bit);
    for (int i = 0; i < count; i++) {
        PpNullUseTup(sequence[i]);
        Tuple::Remove(sequence[i], 0);
    }
    *next = def->prev;
    PpNullUseTup(def);
    Tuple::Remove(def, 0);
    return 1;
}
