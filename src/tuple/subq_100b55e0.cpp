// build: ltcg
// tuple.obj: do two leaves at the end of a tree stand for the same operand.

#include <string.h>

struct tagSYM {
    char field_0[0x28];
    unsigned long number;           // 0x28
};
struct tagBV;

class TupleType {
public:
    unsigned bits;                  // bits 0..11: the size
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

enum FPMOperation { FPM_OP_3 = 3 };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    union { tagSYM *sym; int field_24; };        // 0x24
    union { tagSYM *reg; int field_28; };        // 0x28
    union { tagSYM *indirectSym; int field_2c; };// 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    static unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
    static int __fastcall CmpMemRefFields(Tuple *a, Tuple *b);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
};

struct s_realt;
int __fastcall SymCmpSym(tagSYM *, tagSYM *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
unsigned long __fastcall SbvCount(tagBV *);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
extern "C" int __cdecl _FMexact_match(const s_realt *a, const s_realt *b);

struct s_realt {
    double value;
    short precision;
};

// fmath.obj's comparison (src/fmath/real.cpp), here so that the link passes its first two arguments in registers.
// mask: 1 equal, 2 greater, 4 less.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

// The assertion keeps each read an instruction of its own.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The same object's order over operands (its marker is in subq_100a2480.cpp). It calls the comparison with another mask,
// so the link does not fold the mask into the callee.
int __fastcall Tuple::CmpLeafs(Tuple *a, Tuple *b)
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
        if (*(__int64 *)&a->field_28 == *(__int64 *)&b->field_28)
            return 0;
        return *(__int64 *)&a->field_28 < *(__int64 *)&b->field_28 ? -1 : 1;
    case 8: {
        const s_realt *x = (const s_realt *)&a->field_24, *y = (const s_realt *)&b->field_24;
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
        if (!(char *)a->field_24)
            return -1;
        if (!(char *)b->field_24)
            return 1;
        return strcmp((char *)a->field_24, (char *)b->field_24);
    case 0xa: {
        tagBV *x = (tagBV *)a->field_24, *y = (tagBV *)b->field_24;
        if (SbvCmp(x, y) == 1)
            return 0;
        unsigned long count = SbvCount(y);
        return SbvCount(x) < count ? -1 : 1;
    }
    case 0xb:
        if ((unsigned)a->field_24 == (unsigned)b->field_24)
            return 0;
        return (unsigned)a->field_24 < (unsigned)b->field_24 ? -1 : 1;
    default:
        __assume(0);
    }
}

// @ 0x100b55e0 open 91% frame: the 8-byte stack alignment and the block order; the constant comparison (case 8) stands in the cold area, where only the jump table leads
unsigned char __fastcall Tuple::AreSameFinalLeaf(Tuple *a, Tuple *b)
{
    if (!a)
        return b == 0;
    if (!b)
        return 0;
    if (KindOf(a) != KindOf(b))
        return 0;
    if (!a->type.IsCompatibleWith(b->type))
        return 0;
    switch (a->kind) {
    case 1:
        if (a->reg != b->reg)
            return 0;
        if (a->reg)
            break;
        // fall through: no register, compare the symbol
    case 4:
        if (a->sym != b->sym)
            return 0;
        break;
    case 2:
    case 3:
        if (SymCmpSym(a->sym, b->sym) != 0)
            return 0;
        break;
    case 5:
    case 6:
        if (a->field_2c != b->field_2c)
            return 0;
        if (a->field_38 != b->field_38)
            return 0;
        if ((b->field_1c & 0x1c00) != (a->field_1c & 0x1c00))
            return 0;
        if ((b->field_1c & 0xf) != (a->field_1c & 0xf))
            return 0;
        if (!AreSameFinalLeaf(a->src, b->src))
            return 0;
        if (!AreSameFinalLeaf(a->dst, b->dst))
            return 0;
        break;
    case 7:
        if (*(__int64 *)&a->field_28 != *(__int64 *)&b->field_28)
            return 0;
        break;
    case 8:
        if (!_FMcompare(1, (const s_realt *)&a->field_24, (const s_realt *)&b->field_24))
            return 0;
        break;
    case 10:
        return SbvCmp((tagBV *)a->field_24, (tagBV *)b->field_24);
    case 11:
        break;
    default:
        __assume(0);
        return 0;
    }
    return 1;
}
