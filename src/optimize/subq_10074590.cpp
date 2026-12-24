// The last peepholes on a lowered expression tree, its sources first: pushes a shortening convert into its operand,
// and turns the negated operands of an addition into subtractions.

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d, bit 0: an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    Tuple *prev;                // +0x18
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    unsigned char tree;         // +0x24, of an instruction: 2 while it is part of an expression tree
    char field_25[0xb];
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34

    TupleType &get_tupleType();
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

enum {
    OPASSIGN = 0x510,
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPSUB = 0x52d,
};

// The thread's state from offset 8 on. Reached through its address, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char pad_0[0x123ec];
    int field_123ec;            // 0x123f4 of the thread's block
};
extern __declspec(thread) unsigned char tls_0[0x123f4];

Tuple *OptPushShortConvert(Tuple *, Tuple *);
int OptTryNeg(Tuple *, Tuple *, int);
Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
unsigned long MapOpcode(unsigned long);

// The kind or base type as one bit of a mask, by value.
static __forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned bit = (1 << t->kind) & kinds;
    __assume(bit <= kinds);
    return bit;
}

// The same with the kind loaded before the 1 that is shifted.
static __forceinline unsigned KindFirst(Tuple *t, unsigned kinds)
{
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    unsigned bit = (1 << kind) & kinds;
    __assume(bit <= kinds);
    return bit;
}

static __forceinline unsigned IsInteger(const TupleType &type)
{
    unsigned bit = (1 << type.BaseType()) & 0x1e;
    __assume(bit <= 0x1e);
    return bit;
}

static __forceinline bool isLeaf(Tuple *t)
{
    return KindIn(t, 0xffe) != 0;
}

static __forceinline void FinishTree(Tuple *t)
{
    if (!isLeaf(t)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->tree = 2;
    }
}

// @ 0x10074590 forced 0,1,3,4,5,54,37,6,7,8,30,31,32,33,34,35,36,2,9,10,12,13,15,16,17,18,19,20,21,22,23,28,29,24,25,27,11,14,26/38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53; spill k0x516; reg k4 esi; reg _left$1 edx; reg _convert$1 edx; reg _dst$1 eax
Tuple *__fastcall OptFinalPeeps(Tuple *t, Tuple *parent)
{
    Tuple *next;
    for (Tuple *source = t->src; source; source = next) {
        next = source->next;
        if (source->flags & 1)
            OptFinalPeeps(source, t);
    }
    switch (t->opcode) {
    case OPASSIGN: {
        ThreadState *state = (ThreadState *)&tls_0[8];
        __assume(state != 0);
        if (!state->field_123ec)
            break;
        Tuple *convert = t->src;
        if (convert->opcode != OPCONVERT)
            break;
        Tuple *dst = t->dst;
        if (!KindFirst(dst, 0x7e) || !IsInteger(t->type) || t->type.Size() >= 4)
            break;
        Tuple *value = convert->src;
        if (!IsInteger(value->type) || value->type.Size() != 4)
            break;
        if (!isLeaf(value)) {
            Tuple *operand;
            for (operand = value->src; operand; operand = operand->next) {
                if (!isLeaf(operand)
                    && (operand->opcode != OPCONVERT || operand->src->type.bits != dst->type.bits
                        || !isLeaf(operand->src)))
                    break;
            }
            if (operand)
                break;
        }
        t->src = OptPushShortConvert(t->src, t);
        break;
    }
    case OPADD: {
        Tuple *source = t->src;
        Tuple *before = 0;
        Tuple *last = 0;
        Tuple *saved = source;   // the original keeps the operand twice: in a register and across the call in memory
        for (; source; source = next, saved = next) {
            next = source->next;
            if (t->opcode == OPADD) {
                if (OptTryNeg(saved, t, (t->get_tupleType().bits & 0x1f000) != 0x5000)) {
                    if (!last) {
                        // The first operand is negated: put another one before it.
                        while (next->opcode == OPNEG) {
                            next = next->next;
                            if (!next) {
                                next = t->src->next;
                                break;
                            }
                        }
                        Tuple::UnlinkSrc(t, next);
                        next->next = t->src;
                        t->src = next;
                        if (isLeaf(next))
                            next->operandFlags |= 0x40;
                        last = next;
                        next = t->src->next->next;
                    }
                    if (!before && !next) {
                        t->opcode = MapOpcode(OPSUB);
                        continue;
                    }
                    Tuple *negated = last->next;
                    Tuple::UnlinkSrc(t, negated);
                    Tuple *difference = Tuple::MakeTmpUnary(OPSUB, t->type, negated, 0, 0);
                    FinishTree(difference);
                    Tuple *left;
                    if (before) {
                        Tuple::UnlinkSrc(t, last);
                        left = Tuple::MakeTmpUnary(OPADD, t->type, last, 0, 0);
                        FinishTree(left);
                        before->next = last;
                        last->next = 0;
                        left->src = t->src;
                    } else {
                        left = last;
                    }
                    before = 0;
                    left->next = difference->src;
                    difference->src = left;
                    t->src = difference;
                    difference->next = next;
                    last = difference;
                    continue;
                }
                source = saved;
            }
            before = last;
            last = source;
        }
        if (!t->src->next)
            t = OptLiftSrc(t, parent);
        break;
    }
    }
    return t;
}
