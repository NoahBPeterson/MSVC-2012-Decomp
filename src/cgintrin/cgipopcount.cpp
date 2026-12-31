// build: /Zc:wchar_t-
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)
// Lowers the population count intrinsic to a POPCNT that also defines the flags.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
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
