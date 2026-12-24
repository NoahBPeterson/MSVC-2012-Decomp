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
    // noalias: it keeps neither address, as the original's whole-program link knew; the caller's local shares its slot.
    __declspec(noalias) static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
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

// The assertions in these keep the value read, or the masked bit, apart from the test that uses it.
static __forceinline unsigned IsInteger(Tuple *t)
{
    unsigned bit = (1 << t->type.BaseType()) & 0x1e;
    __assume(bit <= 0x1e);
    return bit;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->ival;
    __assume(t != 0);
    return value;
}

static __forceinline void FinishTree(Tuple *t)
{
    if (!KindIn(t, 0xffe)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->tree = 2;
    }
}

// @ 0x10170250 forced 0,1,77,2,3,4,5,7,8,9,10,11,13,17,28,29,30,31,32,34,26,35,36,37,38,40,41,42,43,44,45,46,6,39,47,48,49,54,55,57,61,62,63,65,66,67,68,69,70,71,73,74,76,33,51,53,52,12,16,18,19,20,21,22,58,60,27/14,15,23,24,25~,50,56,59,64,72,75; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@111GP6IX11@Z1@Z dead=0,5; frame align pad; prio _t$1 first; cse L19 off; cse L21 off; cse L27 off; cse L35 off; cse L51 off; cse L52 off; cse L54 off; cse L58 off; cse L75 off; cse L77 off; cse L79 off; cse L81 off; cse L107 off; reg _leftCount$2 ecx; prio _narrow$1 last; reg _holder$1#2 ecx; reg k0xfff ecx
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
        if (left->opcode != leftOpcode || !left->next)
            break;
        if (left->next->opcode != rightOpcode || left->next->next)
            break;
        Tuple *right = left->next;
        Tuple *sum = 0;
        Tuple *value = left->src;
        if (value->next->opcode == OPADD)
            sum = value->next;
        else if (value->next->opcode == OPCONVERT && value->next->src->opcode == OPADD)
            sum = value->next->src;

        Tuple *count;
        int bits;                   // the two shift counts together
        Tuple *negated;
        Tuple *width;
        _ReadWriteBarrier();        // keeps the test of sum on the path where it is 0
        if (sum && (negated = sum->src)->opcode == OPNEG && negated->next && KindOf(negated->next) == TK_ICONST
            && !(width = negated->next)->next) {
            // x << n | x >> (bits - n)
            bits = (int)ValueOf(width);
            count = negated->src;
            if (!OptAreEqualTrees(count, right->src->next)) {
                if (count->opcode == OPCONVERT)
                    count = count->src;
                if (!OptAreEqualTrees(count, right->src->next))
                    break;
            }
        } else {
            if (KindOf(value->next) != TK_ICONST)
                break;
            Tuple *rightValue = right->src;
            if (KindOf(rightValue->next) != TK_ICONST)
                break;
            bits = (int)ValueOf(value->next) + (int)ValueOf(rightValue->next);
            __int64 leftCount = value->next->ival;
            if (leftCount < rightValue->next->ival) {
                count = value->next;
                // The parameter's whole word is written, here and below, so that id is not cut to 16 bits again.
                *(unsigned *)&id = id == INTRIN_ROTL ? INTRIN_ROTL + 1 : INTRIN_ROTL;
            } else {
                count = rightValue->next;
            }
        }
        if (!bits)
            break;

        TupleType type;
        TupleType resultType;       // the same, for EquivType, which takes its address
        if ((t->type.bits & 0x1f000) == 0x2000 && bits == value->type.Size() * 8) {
            resultType = type = value->type;
        } else {
            // The value was widened before the shifts.
            if (value->opcode != OPCONVERT)
                break;
            Tuple *narrow = value->src;
            if ((narrow->type.bits & 0x1f000) != 0x2000)
                break;
            if (value->type.Size() <= narrow->type.Size())
                break;
            if (!IsInteger(narrow))
                break;
            if (bits != narrow->type.Size() * 8)
                break;
            resultType = type = narrow->type;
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
            if (negation->src != count)
                OptLiftSrc(negation->src, negation);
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
        // FinishTree written out: here the original tests the bit without keeping the masked value.
        if (!((1 << rotate->kind) & 0xffe)) {
            Tuple::DetachInstrMemRefRegs(rotate);
            rotate->tree = 2;
        }
        rotate->tree = 1;
        if (!TupleType::EquivType(resultType, t->type))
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
