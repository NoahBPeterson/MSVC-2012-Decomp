// build: ltcg
// Turning a test of one shifted bit into a bit test.
#include "peep_types.h"

// The thread block; the whole program is one link, so the places in it are constants.
struct ThreadState {
    char pad_0[0xdcf4];
    int field_dcf4;             // 0xdcf4
};
__declspec(thread) ThreadState tls_0;

// The original was linked knowing that this one leaves edx alone. (It is matched in nulluse.cpp.)
__declspec(noinline) void PpNullUseTup(Tuple *t)
{
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
        if (leaf->kind == KIND_REG && leaf->sym->kind == 3)
            leaf->sym->base->use = 0;
}

Tuple *PpFindUniqueDefSequence(Tuple *t, Tuple *limit, Tuple **out, int *count, int flag);

// The same for this one, which keeps none of the addresses it gets. (It is matched in ppis1shiftleft.cpp.)
__declspec(noinline) Tuple *PpIs1ShiftLeft(Tuple *t, Tuple *limit, Tuple **out, Tuple **sequence, int *count)
{
    *count = 0;
    unsigned size = (unsigned short)t->type.bits & 0xfff;
    Tuple *def = PpFindUniqueDefSequence(t, limit, sequence, count, 0);
    if (!def)
        return 0;
    if (def->opcode != 0x288 || size != ((unsigned short)def->type.bits & 0xfff))
        return 0;
    Tuple *shifted = def->src;
    *out = def;
    Tuple *one = PpFindUniqueDefSequence(def, shifted, sequence, count, 0);
    if (!one || one->opcode != 0x13b)
        return 0;
    Tuple *src = one->src;
    if (src->kind != KIND_CONST || *(const __int64 *)&src->word != 1)
        return 0;
    Tuple *amount = def->src->next;
    if (amount->kind != KIND_REG || !amount->reg || amount->reg->kind != 1)
        return amount;
    Tuple *move = PpFindUniqueDefSequence(def, amount, sequence, count, 1);
    if (move != def) {
        if (!move || move->opcode != 0x13b)
            return 0;
        return move->src;
    }
    return def->src->next;
}

// A shorter stand-in for the real one (tupleType/subq_100a2ad0.cpp), as in globlopt/block_move_init_b13.cpp. What counts
// here is only that it reads *this and does not keep its address: another variable can then share the stack slot.
__declspec(noinline) int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    unsigned kinds = 1 << ((bits >> 12) & 0x1f), otherKinds = 1 << ((other.bits >> 12) & 0x1f);
    return ((kinds & 0x1e) && (otherKinds & 0x1e) || (kinds & 0xc0) && (otherKinds & 0xc0)) && Size() == other.Size();
}

// Reads that the original repeats: it does not keep what it has read before a test.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = *(const volatile unsigned char *)&t->kind;
    __assume(kind <= 0x1f);
    return kind;
}

// The __assume keeps the size a value of its own, computed in front of the one it is compared with.
static __forceinline unsigned short SizeOf(const TupleType *type)
{
    unsigned short size = type->Size();
    __assume(type != 0);
    return size;
}

static __forceinline tagSYM *RegOf(const Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(reg != (tagSYM *)1);
    return reg;
}

static __forceinline __int64 ValueOf(const Tuple *t)
{
    const __int64 *value = (const __int64 *)&t->word;
    __assume(value != 0);
    return *value;
}

CHECKED_READ(kind)

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG;
}

static __forceinline bool IsRegOfClass(Tuple *t, int regClass)
{
    if (Read_kind(t) != KIND_REG)
        return false;
    tagSYM *reg = RegOf(t);
    return reg && reg->kind == regClass;
}

static __forceinline bool IsNotRegClass(Tuple *t, int regClass)
{
    return IsReg(t) && !IsRegOfClass(t, regClass);
}

// 1 << kind, computed for each test as in the original.
static __forceinline int KindBit(unsigned char kind)
{
    __assume(kind < 32);
    return 1 << kind;
}

static __forceinline int IsRegOrSymKind(unsigned char kind)
{
    int mask = KindBit(kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRefKind(unsigned char kind)
{
    int mask = KindBit(kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Read through the address of the state, 8 bytes into the thread block, as in the original.
static __forceinline int StateField()
{
    char *state = (char *)&tls_0 + 8;
    __assume(state != 0);
    return *(int *)(state + 0xdcec);
}

// `x & (1 << n)` compared with zero: use the bit test, and the carry flag in the user of the comparison.
// @ 0x10080fb0 forced 0,1,2,3,9,10,11,47,48,4,5,6,7,8,12,13,14,15,16,17,18,19,20,21,22,23,24,25,27,28,30,31,33,35,36,38,39,44,45,46,40,41,43,26,29,32,37~,42/34; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _src$1 first; reg _src$1 edi; reg t786 eax; reg s1021 ecx; reg s1025 edx; reg s1026 ecx; reg t811 ecx; reg t812 ecx; reg t813 ecx; reg t815 ecx
int PpGenBitTest(Tuple *t, Tuple **next)
{
    Tuple *user = Tuple::FindUseSym(t, t->dst->sym, 0);
    unsigned char condition = CCPTupCondcode(user);
    if (condition != 1 && condition != 2)
        return 0;
    Tuple *src = t->src;
    if (KindOf(src->next) != KIND_CONST)
        return 0;
    Tuple *constant = src->next;
    if (ValueOf(constant) != 0) {
        if (!(ValueOf(constant) > 0 && ((ValueOf(constant) - 1) & ValueOf(constant)) == 0))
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
    Tuple *operands = def->src;
    Tuple *shiftDef = 0;
    Tuple *second = operands->next;
    int count = 0;
    if (KindOf(second) == KIND_CONST)
        return 0;
    if (!StateField() || FWvmSafe)
        return 0;

    Tuple *sequence[8];
    Tuple *tested;
    Tuple *number = PpIs1ShiftLeft(def, operands, &shiftDef, sequence, &count);
    if (!number) {
        number = PpIs1ShiftLeft(def, def->src->next, &shiftDef, sequence, &count);
        if (!number)
            return 0;
        tested = def->src;
    } else {
        tested = def->src->next;
    }
    if (!IsRegOrSymKind(tested->kind) && !IsMemRefKind(tested->kind))
        return 0;
    unsigned short size = SizeOf(&type);
    if (number->type.Size() > size)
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
    else if (1 == number->type.Size())
        opcode = 0x160;
    else
        opcode = 0x161 + (2 == number->type.Size());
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
