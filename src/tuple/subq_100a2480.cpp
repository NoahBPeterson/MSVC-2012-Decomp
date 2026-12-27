// build: ltcg
// Tuple::CmpLeafs: an order over operands, by kind, type and value (tuple.obj).
#include <string.h>
#pragma intrinsic(strcmp)

struct s_realt;
struct tagBV;
struct tagSYM {
    char field_0[0x28];
    unsigned long number;
};

// The state every compiler thread has of its own, and the thread variables as they lie in memory. The block stands here
// with its definition so that the state gets its place behind the first two words.
struct ThreadState {
    char field_0[0x123ec];
    int field_123ec;                                // the thread's 0x123f4
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;                              // +8
};
__declspec(thread) ThreadBlock tls_0;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int GetIndex() const;
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &, const TupleType &);
};
extern TupleType g_103f3884, g_103f3888, g_103f388c;    // the three vector types

extern const int g_10002820[42];                            // per-index enregistration results
unsigned char __fastcall TyMdCanEnReg(TupleType type);
// Stand-ins for the real bodies, as in src/tupleType/subq_100a2ad0.cpp: with them the compiler sees which registers and
// memory a call leaves alone.
__declspec(noinline) int TupleType::GetIndex() const { return bits; }
__declspec(noinline) unsigned char __fastcall TyMdCanEnReg(TupleType type)
{
    TupleType *p = &type;
    return (unsigned char)(p->bits & 1);
}
__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

// Not 0 for the base types 1 to 4, the integers.
static __forceinline int IntegerBit(unsigned base) { return (1 << base) & 0x1e; }

// Whether the type is a vector that fits an xmm register.
static __forceinline bool IsVector(const TupleType &type)
{
    return TupleType::EquivType(type, g_103f3884) || TupleType::EquivType(type, g_103f3888) ||
           TupleType::EquivType(type, g_103f388c) || (type.BaseType() == 0xc && type.Size() <= 0x10) ||
           (type.BaseType() == 0xd && type.Size() <= 0x10) || (type.BaseType() == 0xe && type.Size() <= 0x10);
}

// A stand-in too.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned x = a.bits, y = b.bits;
    return (x >> 12) == (y >> 12) && (x & 0xfff) == (y & 0xfff);
}

static __forceinline int StateFlag()
{
    ThreadState *state = &tls_0.state;
    return state->field_123ec;
}

// Whether a value of one type can stand for one of the other: two vectors, or two of the same size that are integers or
// of the base types 6 and 7; an integer goes with those two only if the other value fits a register.
__forceinline int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    if (IntegerBit(BaseType())) {
        if (IntegerBit(other.BaseType()) ||
            (!StateFlag() && (other.BaseType() == 7 || other.BaseType() == 6) && other.CanEnreg()))
            return Size() == other.Size();
        return 0;
    }
    if (BaseType() == 6 || BaseType() == 7) {
        if ((IntegerBit(other.BaseType()) && !StateFlag() && CanEnreg()) ||
            other.BaseType() == 7 || other.BaseType() == 6)
            return Size() == other.Size();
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

    __forceinline const s_realt *Real() const { return (const s_realt *)real; }

    static int CmpMemRefFields(Tuple *a, Tuple *b);
    static int CmpLeafs(Tuple *a, Tuple *b);
};
enum FPMOperation { FPM_OP_3 = 3 };

int SymCmpSym(tagSYM *a, tagSYM *b);
unsigned char FPMOperationIsAllowed(FPMOperation operation);
// The real functions are in src/fmath; bodies stand here because the original passes the first two arguments in
// registers, which the compiler does when it sees the callee and all its callers. The first one is only a stand-in.
struct s_realt { double value; };
extern "C" __declspec(noinline) int __cdecl _FMcompare(int mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    int relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}
extern "C" __declspec(noinline) int __cdecl _FMexact_match(const s_realt *a, const s_realt *b)
{
    return memcmp(&a->value, &b->value, sizeof(double)) == 0;
}
unsigned char SbvCmp(tagBV *a, tagBV *b);
unsigned long SbvCount(tagBV *set);

// @ 0x100a2480 forced 0,1,2,3,4,41,12,14,10,35,8,9,13,15,16,17,5,6,7,23,24,30,25,26,27,28,18,19,20,21,22,29,42,43,44,31,32,33,34~,36,45,46,47,48,49,50,73,51,52,68,69,66,67,37,38,39,40~,64,65,53,54,55,70,71,72,57,58,59,60,61,74,75,62,63,76,77,56~,11~/78,79,80,89,90,81,82,83,84,85,86,87,88; frame align on; counts entry=115471300 v@1=4:40000000,2:3612100,6:116900,12:5014300,14:20622700,16:18000 vflags@1=2 switch@L12=0:3612100,1:29401500,2:116900,3:3600,4:8200,5:5014300,6:20622700,7:18000,8:0,9:0,10:5700,default:0 fill L2#1=107935200/7536300 L4#1=107719300/215900 L6#1=107503900/215400 L8#1=74731000/32772900 L14#1=3118800/482800 L29#1=3058800/526800 L32#1=3052700/6100 L34#1=3052700/0 L39#1=2689900/17872500 L43#1=17900/0 L66#1=100/5700; ftail L10#1 off; lines docs/forced/100a2480.txt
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
            return a->reg ? 1 : -1;                 // else by symbol, as the next two kinds
    case 2:
    case 3:
        return SymCmpSym(a->sym, b->sym);
    case 4:
        if (a->sym == b->sym)
            break;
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
        if (a->type.Size() != b->type.Size())
            return a->type.Size() < b->type.Size() ? -1 : 1;
        break;
    }
    case 7:
        if (a->value == b->value)
            break;
        return a->value < b->value ? -1 : 1;
    case 8: {
        if (FPMOperationIsAllowed(FPM_OP_3)) {
            if (_FMcompare(1, a->Real(), b->Real()))
                break;
            return _FMcompare(4, a->Real(), b->Real()) ? -1 : 1;
        }
        if (_FMexact_match(a->Real(), b->Real()))
            break;
        return _FMcompare(4, a->Real(), b->Real()) ? -1 : 1;
    }
    case 9:
        if (!a->text)
            return -1;
        if (!b->text)
            return 1;
        return strcmp(a->text, b->text);
    case 0xa: {
        tagBV *y = b->bits, *x = a->bits;
        if (SbvCmp(x, y) == 1)
            break;
        unsigned long count = SbvCount(y);
        return SbvCount(x) < count ? -1 : 1;
    }
    case 0xb:
        if (a->address == b->address)
            break;
        return a->address < b->address ? -1 : 1;
    default:
        __assume(0);
    }
    return 0;
}
