// build: /Zc:wchar_t-
#include "accessors.h"
CHECKED_READ(kind)
// Lowers the population count intrinsic to a POPCNT that also defines the flags.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
extern TupleType g_103fa608;
__declspec(noreturn) void assert(const unsigned short *, int);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMOVorLEA(Tuple *);
// @ 0x1024dc50 exact
Tuple *CgiPopCount(Tuple *call, Tuple **args)
{
    Tuple *dst = call->dst;
    Tuple *src = args[0];
    Tuple *flags = Tuple::MakePhysReg(0x161, g_103fa608);
    Tuple *value = src;
    if (!In(Read_kind(dst), 6))
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x145d);
    if (!In(src->kind, 6) && src->kind != 6) {
        value = LoMakeTmpVarReg(src->type);
        Tuple::MakeUnary(LoMOVorLEA(src), src->type, value, src, Tuple::InsertBefore, call);
    }
    Tuple *t = Tuple::MakeUnary(0x2cd, call->type, dst, value, Tuple::InsertBefore, call);
    Tuple::AppendDst(t, flags);
    return t;
}
