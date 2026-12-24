// build: ltcg
// tuple.obj: do two leaves at the end of a tree stand for the same operand.

struct tagSYM;
struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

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
    // The assertion keeps each read a value of its own: the original loads both before it compares.
    unsigned char Kind() const
    {
        unsigned char k = kind;
        __assume(k < 32);
        return k;
    }
    static unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
};

int __fastcall SymCmpSym(tagSYM *, tagSYM *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
struct s_realt {
    double value;
};

// src/fmath/real.cpp has the function itself; its body stands here so that the link passes the first two arguments in
// registers. Ending in two returns, it leaves ecx alone as the original does, and the callers then drop the pushed
// argument with `add esp, 4`. The mask is 1 for equal, 2 for greater, 4 for less.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

// A second caller: with one alone the link would fix the constant mask in the callee.
int __fastcall RealsAreEqual(const s_realt *a, const s_realt *b)
{
    return _FMcompare(1, a, b) && _FMcompare(3, b, a);
}

// @ 0x100b55e0 open 93% layout: whole body, and byte-exact with the lines `frame:align=on` and `layout:0,2,4,5,6,7,8,25,26,21,22,10,11,3,13,14,15,16,17,18,19,20,9,12,1,24/23`. The check cannot see it: case 8 stands in a cold piece (0x102be097, 25 bytes) that only the jump table reaches, data/functions.csv lists that piece as a function of its own, and tools/lib/linked.py looks for cold pieces behind jumps only
unsigned char __fastcall Tuple::AreSameFinalLeaf(Tuple *a, Tuple *b)
{
    if (!a)
        return b == 0;
    if (!b)
        return 0;
    if (a->Kind() != b->Kind())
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
    case 9:
        __assume(0);
    case 11:
        return 1;
    default:
        __assume(0);
    }
    return 1;
}
