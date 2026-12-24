// OptTryNeg: can an operand be negated in place? If so it is (optimize.obj).
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
struct s_realt { unsigned char bytes[10]; };

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                    // 0x24; a floating constant's value starts here
    __int64 value;                  // 0x28, of an integer constant
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static __int64 FixIval(__int64 value, TupleType type);
    static __int64 MinValForType(TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
};

extern __declspec(thread) int tls_f6ec;             // set when a pass changed the tree
extern s_realt Flzero;

int OptTryNeg(Tuple *t, Tuple *parent, int mode);
Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertUnary(unsigned long opcode, Tuple *src, Tuple *parent);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
unsigned long MapOpcode(unsigned long opcode);
extern "C" int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b);

enum { TYPE_SIGNED = 1, TYPE_UNSIGNED = 2, TYPE_POINTER = 4, TYPE_FLOAT = 5 };
enum { KIND_INTCONST = 7 };
enum { OP_INTCONST = 0x4f7, OP_FLOATCONST = 0x4f9, OP_CONVERT = 0x514, OP_NOT = 0x515, OP_NEG = 0x516, OP_ADD = 0x52c,
       OP_SUB = 0x52d, OP_MUL = 0x52e, OP_SHL = 0x530, OP_DIV = 0x534 };

// How much a negation may cost: nothing, or a constant that is larger, or signed, or any.
enum { NEG_FREE, NEG_SMALLER, NEG_SIGNED, NEG_ALWAYS };

// Tuple::FixIval, which the original's profile inlined at two of its calls.
static __forceinline __int64 CutToType(__int64 value, TupleType type)
{
    unsigned shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 31;
    if (base == 2 || base == 4)
        value &= ~0ui64 >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}

// Read before the call that it is compared with, as the original does.
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}

// 1 << base, tested as a value.
static __forceinline int IsIntegerType(unsigned base)
{
    int mask = (1 << base) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool NegateOneSource(Tuple *t, int mode)
{
    for (Tuple *src = t->src; src; src = src->next)
        if (OptTryNeg(src, t, mode))
            return true;
    return false;
}

// @ 0x100747c0 open 91% layout: whole body; left: the profile's block order with 150 bytes moved away, the constant 8 of
// the integer constant's case kept in edx (ours stores it as the shift's first value), the registers the link gave
// _FMcompare's first two arguments, and OptInsertUnary's unread first argument
int OptTryNeg(Tuple *t, Tuple *parent, int mode)
{
    for (;;) {
        switch (t->opcode) {
        case OP_INTCONST: {
            unsigned base = t->type.BaseType();
            if (base == TYPE_SIGNED) {
                if (CutToType(-t->value, t->type) == t->value)
                    return 0;
            } else if (t->type.Size() >= 8)
                return 0;
            if (mode >= 3
                || mode >= 2 && base == TYPE_SIGNED
                || mode >= 1 && (unsigned __int64)CutToType(-t->value, t->type) < (unsigned __int64)t->value
                || base == TYPE_UNSIGNED && mode >= 0
                   && (unsigned __int64)Tuple::FixIval(-t->value, t->type) < (unsigned __int64)t->value) {
                t->value = Tuple::FixIval(-t->value, t->type);
                tls_f6ec = 1;
                return 1;
            }
            return 0;
        }
        case OP_FLOATCONST:
            if (mode < 1 && !_FMcompare(4, (s_realt *)&t->sym, &Flzero))
                return 0;
            OptConstFold(OptInsertUnary(OP_NEG, t, parent), parent);
            tls_f6ec = 1;
            return 1;
        case OP_CONVERT: {
            unsigned base = t->type.BaseType();
            if (IsIntegerType(base) && t->src->type.Size() < t->type.Size())
                return 0;
            if (base == TYPE_FLOAT && t->src->type.BaseType() == TYPE_UNSIGNED)
                return 0;
            Tuple *src = t->src;
            if (src->type.BaseType() == TYPE_FLOAT && base == TYPE_UNSIGNED)
                return 0;
            if (base == TYPE_FLOAT && src->kind == KIND_INTCONST) {
                if (src->value == 0 || ValueOf(src) == Tuple::MinValForType(src->type))
                    return 0;
            }
            parent = t;
            t = t->src;
            continue;
        }
        case OP_SHL:
            parent = t;
            t = t->src;
            continue;
        case OP_NOT:
            if (mode != 3)
                return 0;
            t->opcode = MapOpcode(OP_ADD);
            Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, 1));
            tls_f6ec = 1;
            return 1;
        case OP_NEG:
            OptLiftSrc(t, parent);
            tls_f6ec = 1;
            return 1;
        case OP_SUB:
            if (!OptTryNeg(t->src, t, mode))
                return 0;
            t->opcode = MapOpcode(OP_ADD);
            tls_f6ec = 1;
            return 1;
        case OP_DIV:
            if (t->type.BaseType() == TYPE_UNSIGNED)
                return 0;
            // fall through
        case OP_MUL:
            // The cheapest change first.
            if (NegateOneSource(t, 0))
                return 1;
            if (mode >= 1 && NegateOneSource(t, 1))
                return 1;
            if (mode >= 2 && NegateOneSource(t, 2))
                return 1;
            if (mode >= 3 && NegateOneSource(t, 3))
                return 1;
            return 0;
        default:
            return 0;
        }
    }
}
