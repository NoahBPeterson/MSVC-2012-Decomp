// (x << c1) | (x >> c2) seen as a rotate.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class TupleType {
public:
    unsigned bits;              // the size in bytes, the base type from bit 12 on
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    Tuple *prev;                // +0x18
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    unsigned char tree;         // +0x24, of an instruction: 2 while it is part of an expression tree
    char field_25[3];
    __int64 ival;               // +0x28, of an integer constant
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34

    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *source);
    static void Free(Tuple *t);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                                   unsigned short id, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

enum {
    TK_ICONST = 7,
    OPASSIGN = 0x50d,
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPSHL = 0x530,
    OPOR = 0x532,
    OPSHR = 0x537,
    OPINTRINSIC = 0x53a,
    INTRIN_ROTL = 0x9f,
};

int OptAreEqualTrees(Tuple *a, Tuple *b);
Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
int InDPStubProcessing();
extern TupleType g_103e8200;    // a 32-bit integer
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_f6ec;     // set when a tree was changed

static __forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned bit = (1 << t->kind) & kinds;
    __assume(bit <= kinds);
    return bit;
}

static __forceinline unsigned IsInteger(Tuple *t)
{
    unsigned bit = (1 << ((*(volatile unsigned *)&t->type >> 12) & 0x1f)) & 0x1e;
    __assume(bit <= 0x1e);
    return bit;
}

// These are read from memory at every use.
static __forceinline Tuple *NextOf(Tuple *t)
{
    return *(Tuple *volatile *)&t->next;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    __assume(kind <= 16);
    return kind;
}

static __forceinline Tuple *SourceOf(Tuple *t)
{
    return *(Tuple *volatile *)&t->src;
}

static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = *(volatile __int64 *)&t->ival;
    return value;
}

static __forceinline unsigned TypeBits(Tuple *t)
{
    return *(volatile unsigned *)&t->type;
}

static __forceinline unsigned short SizeOf(Tuple *t)
{
    return *(volatile unsigned short *)&t->type & 0xfff;
}

static __forceinline bool IsWider(unsigned short size, unsigned short than)
{
    return size > than;
}

static __forceinline void FinishTree(Tuple *t)
{
    if (!KindIn(t, 0xffe)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->tree = 2;
    }
}

// @ 0x10170250 open 92% regalloc: with frame align pad, conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@111GP6IX11@Z1@Z dead=0,5, prio _t$1 first, prio _narrow$1 last, cse L19#4 off, cse L58#2 off, reg _holder$1 ebx, reg _holder$1#2 ecx and reg _leftCount$2 ecx, what differs besides the block order is where left->next is copied from eax to ebx (after the test of its next in the original, before it here), the order of three stack slots and a few instructions; about 40 spellings of left->next and right did not move the copy
Tuple *OptRotatePeep(Tuple *parent, Tuple *t, unsigned short id)
{
    do {                            // left by break when t stays as it is
        if (t->type.Size() > 8 || t->opcode != OPOR)
            break;
        if (tls_123f4 || InDPStubProcessing())
            break;

        unsigned long leftOpcode, rightOpcode;
        if (id == INTRIN_ROTL) {
            leftOpcode = OPSHR;
            rightOpcode = OPSHL;
        } else {
            leftOpcode = OPSHL;
            rightOpcode = OPSHR;
        }
        Tuple *left = t->src;
        if (left->opcode != leftOpcode || !NextOf(left))
            break;
        if (left->next->opcode != rightOpcode || left->next->next)
            break;
        Tuple *sum = 0;
        Tuple *value = left->src;
        Tuple *right = left->next;
        if (value->next->opcode == OPADD)
            sum = value->next;
        else if (value->next->opcode == OPCONVERT && value->next->src->opcode == OPADD)
            sum = NextOf(value)->src;

        Tuple *count;
        TupleType total;            // the two shift counts together, later the type of the rotate
        Tuple *negated;
        Tuple *width;
        _ReadWriteBarrier();        // keeps the test of sum on the path where it is 0
        if (sum && (negated = sum->src)->opcode == OPNEG && NextOf(negated) && KindOf(NextOf(negated)) == TK_ICONST
            && !(width = NextOf(negated))->next) {
            // x << n | x >> (bits - n)
            total.bits = (int)ValueOf(width);
            count = negated->src;
            if (!OptAreEqualTrees(count, right->src->next)) {
                if (count->opcode == OPCONVERT)
                    count = count->src;
                if (!OptAreEqualTrees(count, right->src->next))
                    break;
            }
        } else {
            if (KindOf(NextOf(value)) != TK_ICONST)
                break;
            Tuple *rightValue = right->src;
            if (KindOf(NextOf(rightValue)) != TK_ICONST)
                break;
            total.bits = (int)ValueOf(NextOf(value)) + (int)ValueOf(NextOf(rightValue));
            __int64 leftCount = NextOf(value)->ival;
            if (leftCount < rightValue->next->ival) {
                count = NextOf(value);
                // The parameter's whole word is written, here and below, so that id is not cut to 16 bits again.
                *(unsigned *)&id = id == INTRIN_ROTL ? INTRIN_ROTL + 1 : INTRIN_ROTL;
            } else {
                count = rightValue->next;
            }
        }
        // read back from memory, as the original does
        int bits = *(volatile int *)&total.bits;
        if (!bits)
            break;

        TupleType type;
        if ((TypeBits(t) & 0x1f000) == 0x2000 && bits == SizeOf(value) * 8) {
            total = type = value->type;
        } else {
            // The value was widened before the shifts.
            if (value->opcode != OPCONVERT)
                break;
            Tuple *narrow = value->src;
            if ((TypeBits(narrow) & 0x1f000) != 0x2000)
                break;
            if (!IsWider(SizeOf(value), SizeOf(narrow)))
                break;
            if (!IsInteger(narrow))
                break;
            if (total.bits != SizeOf(narrow) * 8)
                break;
            total = type = narrow->type;
            if (!parent)
                break;
            if (((unsigned short)parent->type.bits ^ (unsigned short)type.bits) & 0xfff)
                break;
        }
        switch (type.bits & 0xfff) {
        case 1:
            *(unsigned *)&id = id == INTRIN_ROTL ? 0x5f7 : 0x5f5;
            break;
        case 2:
            *(unsigned *)&id = id == INTRIN_ROTL ? 0x5f8 : 0x5f6;
            break;
        case 8:
            *(unsigned *)&id = id == INTRIN_ROTL ? 0x32d : 0x32e;
            break;
        }
        if (!OptAreEqualTrees(value, right->src))
            break;
        if ((t->type.bits ^ type.bits) & 0x1ffff)
            value = OptLiftSrc(value, left);

        Tuple *holder;
        if (sum) {
            Tuple *negation = sum->src;
            if (SourceOf(negation) != count)
                OptLiftSrc(SourceOf(negation), negation);
            holder = sum->src;
        } else {
            holder = count == left->src->next ? left : right;
        }
        Tuple::UnlinkSrc(holder, count);
        if (count->type.Size() > 4)
            count = OptInsertConvert(count, 0, g_103e8200);
        count = Tuple::MakeTmpUnary(OPASSIGN, count->type, count, 0, 0);
        FinishTree(count);
        Tuple::UnlinkSrc(left, value);
        Tuple *copy = Tuple::MakeTmpUnary(OPASSIGN, type, value, 0, 0);
        FinishTree(copy);
        Tuple *rotate = Tuple::MakeTmpIntrinsic(OPINTRINSIC, type, copy->dst, count->dst, 0, 0, id, 0, 0);
        if (!((1 << rotate->kind) & 0xffe)) {
            Tuple::DetachInstrMemRefRegs(rotate);
            rotate->tree = 2;
        }
        rotate->tree = 1;
        if (!TupleType::EquivType(total, t->type))
            rotate = OptInsertConvert(rotate, 0, t->type);
        if (parent)
            Tuple::ReplaceSrc(parent, t, rotate);
        else
            Tuple::Free(t);
        t = rotate;
        tls_f6ec = 1;
    } while (0);
    return t;
}
