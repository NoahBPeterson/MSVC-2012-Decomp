// build: ltcg
// Turning a test of one shifted bit into a bit test.
#include "peep_types.h"

struct ThreadState { char field_8[0xdcec]; int field_dcf4; };
extern __declspec(thread) char tls_70[];

// The original was linked knowing that this one leaves edx alone. (It is matched in nulluse.cpp.)
__declspec(noinline) void PpNullUseTup(Tuple *t)
{
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
        if (leaf->kind == KIND_REG && leaf->sym->kind == 3)
            leaf->sym->base->use = 0;
}

// Reads that the original repeats: it does not keep what it has read before a test.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = *(const volatile unsigned char *)&t->kind;
    __assume(kind <= 0x1f);
    return kind;
}

static __forceinline tagSYM *RegOf(const Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(reg != (tagSYM *)1);
    return reg;
}

static __forceinline __int64 ValueOf(const Tuple *t)
{
    __int64 value = t->Value();
    __assume(value != 0x7fffffffffffffff);
    return value;
}

static __forceinline bool IsNotRegClass(unsigned char kind, Tuple *t, int regClass)
{
    return kind == KIND_REG && (!RegOf(t) || RegOf(t)->kind != regClass);
}

// `x & (1 << n)` compared with zero: use the bit test, and the carry flag in the user of the comparison.
// @ 0x10080fb0 open 91% regalloc: with speed off, conv Remove dead 1, reg i ebx, reg t edi, reg src edi and prio def last about 90 instructions differ: the original keeps type in esi although its address is passed to IsCompatibleWith (link knowledge of that callee, whose body is not finished), and does not keep the constant between its tests
int PpGenBitTest(Tuple *t, Tuple **next)
{
    Tuple *user = Tuple::FindUseSym(t, t->dst->sym, 0);
    unsigned char condition = CCPTupCondcode(user);
    if (condition != 1 && condition != 2)
        return 0;
    Tuple *src = t->src;
    if (KindOf(src->next) != KIND_CONST)
        return 0;
    if (ValueOf(src->next) != 0) {
        Tuple *constant = src->next;
        if (!(ValueOf(constant) > 0 && (ValueOf(constant) & (ValueOf(constant) - 1)) == 0))
            return 0;
    }
    if (!IsRegOrSym(src->kind) || src->type.Size() == 1)
        return 0;
    TupleType type = src->type;
    TupleType expected = type;
    if (src->sym->defs != 2 || src->sym->uses != 2)
        return 0;
    Tuple *def = Tuple::FindDef(t, src, 0);
    if (def->opcode != 0xa)
        return 0;
    Tuple *shiftDef = 0;
    int count = 0;
    if (KindOf(def->src->next) == KIND_CONST)
        return 0;
    ThreadState *state = (ThreadState *)(tls_70 - 0x68);
    __assume(state != 0);
    if (!state->field_dcf4 || FWvmSafe)
        return 0;

    Tuple *sequence[8];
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
    if (expected.IsCompatibleWith(number->type))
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

    unsigned char kind = KindOf(tested);
    if (!IsNotRegClass(kind, tested, 1) || !IsNotRegClass(kind, tested, 2)) {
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
