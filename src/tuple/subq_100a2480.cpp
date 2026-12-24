// build: /O2
// Tuple::CmpLeafs: an order over operands, by kind, type and value (tuple.obj).
#include <string.h>

struct s_realt;
struct tagBV;
struct tagSYM {
    char field_0[0x28];
    unsigned long number;
};

// The thread's state after the first variables; its address is taken first, then the member.
struct ThreadState {
    char field_0[0x123ec];
    int field_123ec;                                // the thread's 0x123f4
};
extern __declspec(thread) ThreadState tls_8;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &, const TupleType &);
};
extern TupleType g_103f3884, g_103f3888, g_103f388c;    // the three vector types

static __forceinline bool IsInteger(const TupleType &type) { return ((1 << type.BaseType()) & 0x1e) != 0; }
static __forceinline bool SameSize(const TupleType &a, const TupleType &b) { return ((a.bits ^ b.bits) & 0xfff) == 0; }

// Whether the type is a vector that fits an xmm register.
static __forceinline bool IsVector(const TupleType &type)
{
    return TupleType::EquivType(type, g_103f3884) || TupleType::EquivType(type, g_103f3888) ||
           TupleType::EquivType(type, g_103f388c) || (type.BaseType() == 0xc && type.Size() <= 0x10) ||
           (type.BaseType() == 0xd && type.Size() <= 0x10) || (type.BaseType() == 0xe && type.Size() <= 0x10);
}

__forceinline int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    if (IsInteger(*this)) {
        if (IsInteger(other))
            return SameSize(*this, other);
        ThreadState *state = &tls_8;
        if (!state->field_123ec && (other.BaseType() == 6 || other.BaseType() == 7) && other.CanEnreg())
            return SameSize(*this, other);
        return 0;
    }
    if (BaseType() == 6 || BaseType() == 7) {
        if (IsInteger(other)) {
            ThreadState *state = &tls_8;
            if (!state->field_123ec && CanEnreg())
                return SameSize(*this, other);
        }
        if (other.BaseType() == 6 || other.BaseType() == 7)
            return SameSize(*this, other);
        return 0;
    }
    return IsVector(*this) && IsVector(other);
}

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    TupleType type;
    char field_14[0x10];
    union { tagSYM *sym; tagBV *bits; char *text; unsigned address; char real[1]; };
    union { tagSYM *reg; __int64 value; struct { int field_28, field_2c; }; };
    Tuple *src;
    Tuple *dst;

    static int CmpMemRefFields(Tuple *a, Tuple *b);
    static int CmpLeafs(Tuple *a, Tuple *b);
};
enum FPMOperation { FPM_OP_3 = 3 };

int SymCmpSym(tagSYM *a, tagSYM *b);
unsigned char FPMOperationIsAllowed(FPMOperation operation);
extern "C" int __cdecl _FMcompare(int operation, const s_realt *a, const s_realt *b);
extern "C" int __cdecl _FMexact_match(const s_realt *a, const s_realt *b);
unsigned char SbvCmp(tagBV *a, tagBV *b);
unsigned long SbvCount(tagBV *set);

// @ 0x100a2480 open 84% layout: whole; block order, registers and the counts of the profile are left
int Tuple::CmpLeafs(Tuple *a, Tuple *b)
{
    if (a == b)
        return 0;
    if (!a)
        return -1;
    if (!b)
        return 1;
    if (a->kind != b->kind)
        return a->kind < b->kind ? -1 : 1;
    if (!a->type.IsCompatibleWith(b->type))
        return a->type.bits < b->type.bits ? -1 : 1;
    switch (a->kind) {
    case 1:
        if (a->reg != b->reg)
            return a->reg ? 1 : -1;
    case 2:
    case 3:
        return SymCmpSym(a->sym, b->sym);
    case 4:
        if (a->sym == b->sym)
            return 0;
        return a->sym->number < b->sym->number ? -1 : 1;
    case 5:
    case 6: {
        int order = CmpMemRefFields(a, b);
        if (order)
            return order;
        order = CmpLeafs(a->src, b->src);
        if (order)
            return order;
        order = CmpLeafs(a->dst, b->dst);
        if (order)
            return order;
        if (a->type.Size() == b->type.Size())
            return 0;
        return a->type.Size() < b->type.Size() ? -1 : 1;
    }
    case 7:
        if (a->value == b->value)
            return 0;
        return a->value < b->value ? -1 : 1;
    case 8: {
        const s_realt *x = (const s_realt *)&a->real, *y = (const s_realt *)&b->real;
        if (FPMOperationIsAllowed(FPM_OP_3)) {
            if (_FMcompare(1, x, y))
                return 0;
            return _FMcompare(4, x, y) ? -1 : 1;
        }
        if (_FMexact_match(x, y))
            return 0;
        return _FMcompare(4, x, y) ? -1 : 1;
    }
    case 9:
        if (!a->text)
            return -1;
        if (!b->text)
            return 1;
        return strcmp(a->text, b->text);
    case 0xa: {
        tagBV *x = a->bits, *y = b->bits;
        if (SbvCmp(x, y) == 1)
            return 0;
        unsigned long count = SbvCount(y);
        return SbvCount(x) < count ? -1 : 1;
    }
    case 0xb:
        if (a->address == b->address)
            return 0;
        return a->address < b->address ? -1 : 1;
    default:
        __assume(0);
    }
}
