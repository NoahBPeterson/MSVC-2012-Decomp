// build: ltcg /GS
// Lowering: which divisions get a sequence of their own, and turning a float store of an integer copy into an integer
// one.
//
// our_abs64 (matched in src/misc) and _FMcompare stand here too: the original relies on the registers they leave alone.
// _FMrt_r4 and Tuple::MakeIntConst decide the /GS cookie of LoTurnFloatIntoInt: from the first body c2 sees that the
// local it writes to is safe, so that the local keeps its place far from the cookie, and from the second that the
// function has a by-value argument its callee never writes through, for which GSOpt keeps the cookie all the same.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "real_constant.h"

enum TyBaseType { TyInt = 1, TyUnsigned = 2, TyFloat = 5 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    friend unsigned MakeType(TyBaseType base, unsigned short size);
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline explicit TupleType(unsigned b) : bits(b) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline bool IsBase(unsigned base) const { return (bits & 0x1f000) == base << 12; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

__forceinline unsigned MakeType(TyBaseType base, unsigned short size)
{
    TupleType type;
    type.Init(base, size, DefaultAlign);
    return type.bits;
}

// A type as a plain word, which a store through a pointer cannot change.
struct TypeWord {
    unsigned bits;
    __forceinline TypeWord(unsigned b) : bits(b) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple;
struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[0x14];
    Tuple *def;                                     // 0x18: its only definition
};

// Offsets as in src/include/tuple.h.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    int field_1c;
    int field_20;
    union {
        tagSYM *sym;                                // 0x24: a register or symbol operand
        int real[1];                                // a real constant
    };
    __int64 value;                                  // 0x28: an integer constant
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
};

// Twenty bytes in the original's frame; what else it holds is not known.
#pragma pack(push, 4)
union RealBits {
    double real;
    float single;
    __int64 bits;
    char whole[20];
};
#pragma pack(pop)

struct tagBLOCK { char field_0[0x1c]; Tuple *firstTuple; };
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; tagFLOWGRAPH *graph; };

// The compiler's thread-local state; its code points at offset 8 and counts from there.
struct ThreadState {
    char field_8[0xdd00];
    int field_dd08;                                 // 0xdd08
    char field_dd0c[0x1073c - 0xdd0c];
    int field_1073c;                                // 0x1073c
    char field_10740[0x116a8 - 0x10740];
    int realConstants;                              // 0x116a8: real constants other than zero seen
};
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_block;

extern s_realt Flzero;

extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}
extern "C" __declspec(noinline) int __cdecl _FMrt_r4(const s_realt *from, float *to)
{
    *to = (float)from->value;
    return 0;
}

__declspec(noinline) __int64 our_abs64(__int64 value)
{
    if (value >= 0)
        return value;
    return -value;
}

char *__fastcall getmem(unsigned pool, unsigned size);
// Only what matters to its callers: the matched body is in src/tuple/makeintconst.cpp.
__declspec(noinline) Tuple *Tuple::MakeIntConst(TupleType type, __int64 value)
{
    Tuple *t = (Tuple *)getmem(0, sizeof(Tuple));
    t->type = type;
    t->value = value;
    return t;
}

static __forceinline Tuple *Read_src(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *Read_next(Tuple *t) { Tuple *next = t->next; _ReadWriteBarrier(); return next; }
static __forceinline unsigned char Read_kind(Tuple *t) { return t->kind; }
static __forceinline __int64 Read_value(Tuple *t) { __assume(t != 0); return t->value; }
static __forceinline Tuple *Divisor(Tuple *t) { return Read_next(t); }
static __forceinline bool IsIntConst(Tuple *t) { return Read_kind(t) == 7; }

// Has the constant one bit set (or none)? It is read once for each our_abs64: the original has a copy of the value in a
// second pair of registers, and one variable for both gives one call.
static __forceinline bool HasOneBit(Tuple *c)
{
    __int64 a = c->value;
    __int64 b = c->value;
    return ((our_abs64(a) - 1) & our_abs64(b)) == 0;
}

static __forceinline unsigned BaseOf(Tuple *t) { __assume(t != 0); return t->type.BaseType(); }
static __forceinline bool IsByTwo(Tuple *src) { return IsIntConst(Divisor(src)) && our_abs64(Read_value(Divisor(src))) == 2; }
// The type is read twice on purpose: with one read c2 knows in the second test that the first one failed there, and
// the original does not. The remainder case is one returned expression, and the division case returns 0 itself: that is
// what makes c2 keep a zero in a register for the compares.
// @ 0x1014d4a0 forced 0,10,19,20,21,23,24,26,27,28,1,2,4,5,6,7,8,9,16,25,11,12,13,14,15,17,18/3,22; speed off; cse L8#6 off; recalc _a$1 off; recalc _a$2 off; reg _a$2 edx; reg _a$1 esi; reg _src$1#1 edi
int __fastcall LoSpecialDivRem(Tuple *t)
{
    switch (t->opcode) {
    case 0x534: {
        unsigned base = BaseOf(t);
        unsigned again = BaseOf(t);
        if (base == TyUnsigned) {
            Tuple *src = t->src;
            if (IsIntConst(Divisor(src)) && our_abs64(Read_value(Divisor(src))) > 0 && HasOneBit(Divisor(src)) && Read_value(Divisor(src)) != 0)
                return 1;
        }
        if (again == TyInt) {
            Tuple *src = t->src;
            if (IsIntConst(Divisor(src)) && (tls_block.state.field_dd08 || tls_block.state.field_1073c != 2) &&
                our_abs64(Read_value(Divisor(src))) == 2)
                return 1;
        }
        return 0;
    }
    case 0x535:
        return (tls_block.state.field_dd08 || tls_block.state.field_1073c != 2) && t->type.IsBase(TyInt) &&
               IsByTwo(t->src);
    }
    return 0;
}

// Kinds 1 and 2 are the operands that have a symbol.
static __forceinline bool HasSymbol(Tuple *t) { return ((1 << t->kind) & 6) != 0; }
static __forceinline ThreadState *State() { ThreadState *state = &tls_block.state; __assume(state != 0); return state; }

// A move of a real that only copies memory is done with integers of the same size.
// @ 0x1014dfb0 forced 0,1,2,10,25,26,11,12,13,18,20,21,22,3,4,5,8,9,6,7,14,15,17,19,16/23,24; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
void __fastcall LoTurnFloatIntoInt(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->firstTuple; t; t = t->next) {
        if (t->type.IsBase(TyFloat)) {
            for (Tuple *src = t->src; src; src = src->next)
                if (src->kind == 8 && _FMcompare(1, (const s_realt *)src->real, &Flzero))
                    ++State()->realConstants;
        }
        if (t->opcode != 0x510 || !t->type.IsBase(TyFloat))
            continue;
        Tuple *dst = t->dst;
        if (dst->kind != 6)
            continue;
        Tuple *src = t->src;
        if (src->kind == 8) {
            TypeWord type = MakeType(TyUnsigned, t->type.Size());
            t->type.bits = type.bits;
            dst->type.bits = type.bits;
            RealBits value;
            if (type.Size() == 8)
                value.real = *(double *)src->real;
            else
                _FMrt_r4((const s_realt *)src->real, &value.single);
            Tuple::ReplaceSrc(t, src, Tuple::MakeIntConst(TupleType(type.bits), value.bits));
        } else if (src->kind == 6) {
            TypeWord type = MakeType(TyUnsigned, t->type.Size());
            t->type.bits = type.bits;
            dst->type.bits = type.bits;
            src->type.bits = type.bits;
        } else if (HasSymbol(src)) {
            Tuple *def = src->sym->def;
            if (def && def->opcode == 0x510 && def->src->kind == 6) {
                TypeWord type = MakeType(TyUnsigned, t->type.Size());
                t->type.bits = type.bits;
                dst->type.bits = type.bits;
                src->type.bits = type.bits;
                src->sym->type.bits = type.bits;
                def->type.bits = type.bits;
                def->dst->type.bits = type.bits;
                def->src->type.bits = type.bits;
            }
        }
    }
}

// Not in the original: second callers, without which the link would inline our_abs64 and MakeIntConst and fix
// _FMcompare's arguments.
Tuple *MakeUnsignedConst(TupleType type, unsigned value) { return Tuple::MakeIntConst(type, value); }
__int64 AbsoluteOf(Tuple *t) { return our_abs64(t->value); }
int IsBelow(unsigned short mask, Tuple *a, Tuple *b) { return _FMcompare(mask, (const s_realt *)a->real, (const s_realt *)b->real); }
