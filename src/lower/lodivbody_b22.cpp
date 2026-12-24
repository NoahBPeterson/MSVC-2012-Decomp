// build: ltcg
// lower.obj: LoDivBody lowers a division or remainder to the machine's instruction, with its fixed registers.
//
// The body of our_abs64 (matched in src/misc) stands here too: the original keeps ecx over its call.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "real_constant.h"
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };
struct tagBV;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline int Bits() const { return (bits & 0xfff) * 8; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

// An entry of the register table, 0x64 bytes each.
struct tagSYM {
    char field_0[0x64];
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
    int flags;                                      // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {
        struct {                                    // an instruction
            unsigned short field_24;
            unsigned char field_26;
        };
        int real[1];                                // a real constant
    };
    union {
        tagSYM *reg;                                // 0x28
        __int64 value;                              // an integer constant
    };
    Tuple *src;                                     // 0x30

    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeInstrNoSrc(unsigned long op, TupleType type, Tuple *dst,
                                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int how);
};

// The compiler's thread-local state; its code points at offset 8 and counts from there.
struct ThreadState {
    char field_8[0xdcb0];
    int firstLine;                                  // 0xdcb8
    char field_dcbc[0x4c];
    int field_dd08;                                 // 0xdd08
    char field_dd0c[0x1054];
    tagBV *divideWarned;                            // 0xed60: a bit for each line that was warned about
    tagBV *moduloWarned;                            // 0xed64
    char field_ed68[0x19d4];
    int field_1073c;                                // 0x1073c
    char field_10740[0xcb4];
    tagSYM *regTable;                               // 0x113f4
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_block;

extern TupleType g_103fa7ac;
extern TupleType g_103fa7b0;
extern TupleType g_103fa7bc;
extern TupleType g_103fa7d0;
extern s_realt Flzero;

void __cdecl warning(unsigned number, int level, ...);
unsigned long MapOpcode(unsigned long op);
unsigned long LinVirtualToPhysicalLine(unsigned long line);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvSetBit(tagBV *bv, unsigned long bit);
Tuple *LoDivOrRemByPow2(Tuple *t);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *SymMakeTmpVar(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);

extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

__declspec(noinline) __int64 our_abs64(__int64 value)
{
    _ReadWriteBarrier();                            // without it the link makes one call of the three
    if (value >= 0)
        return value;
    return -value;
}

// Reading the size through a 16-bit field keeps the two conversions of it apart, as the original has them.
struct Low { unsigned long low : 16; };
static __forceinline unsigned long Widened(unsigned short n) { return ((Low *)&n)->low; }
static __forceinline bool HasOneBit(__int64 value)
{
    __int64 lower = our_abs64(value);
    lower -= 1;
    lower &= our_abs64(value);
    return lower == 0;
}
static __forceinline __int64 ValueOf(Tuple *t) { __int64 value = t->value; __assume(t != 0); return value; }
static __forceinline ThreadState *State() { ThreadState *state = &tls_block.state; __assume(state != 0); return state; }
static __forceinline tagSYM *Register(int number) { return &tls_block.state.regTable[number]; }
static __forceinline unsigned long PhysicalLine(Tuple *t) { return LinVirtualToPhysicalLine(t->line + tls_block.state.firstLine); }

// The float case stands last: the original keeps its rare blocks in this order, and the constant 1 gets its registers from it.
// @ 0x1014db90 forced 0,1,11,2,13,14,27,21,22,23,37,38,39,40,47,48,4,5,6,7,41,46,3,8,17,18,19,20,9,10,28,15/12,24,31,42,43,32,25,35,44,36,33,45,34,26,29,30,16; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; counts entry=100000 fill; reg t995 ebx; reg _size$1#4 ecx; reg s1278 edx; reg _dividend$1#4 edx; order 15 36 < 34; order 15 71 < 65; order 19 12 < 11; order 19 24 < 23
int __fastcall LoDivBody(Tuple *t, Tuple **out)
{
    TupleType type = t->type;
    Tuple *divisor = t->src->next;
    unsigned base = type.BaseType();
    if ((1 << base) & 0x1e) {
        if (divisor->kind == 7 && divisor->value == 0) {
            if (t->opcode == 0x534) {
                if (!(t->field_26 & 1) || !SbvTestBit(tls_block.state.divideWarned, PhysicalLine(t))) {
                    warning(3, 0x2d3);
                    SbvSetBit(tls_block.state.divideWarned, PhysicalLine(t));
                }
            } else {
                if (!(t->field_26 & 1) || !SbvTestBit(tls_block.state.moduloWarned, PhysicalLine(t))) {
                    warning(3, 0x2d4);
                    SbvSetBit(tls_block.state.moduloWarned, PhysicalLine(t));
                }
            }
        }
        if (divisor->kind == 7 && (tls_block.state.field_dd08 || tls_block.state.field_1073c != 2)) {
            __int64 value = ValueOf(divisor);
            if (value != 0 && value != -1 && our_abs64(value) > 0 && HasOneBit(value)) {
                Tuple *lowered = LoDivOrRemByPow2(t);
                if (lowered) {
                    Tuple::Remove(t, 0);
                    *out = lowered;
                    return 1;
                }
            }
        }

        // The instruction wants the divisor first.
        Tuple *dividend = t->src;
        t->src = divisor;
        dividend->next = divisor->next;
        divisor->next = dividend;
        if (base == 1) {
            t->opcode = MapOpcode(0xf3);
            unsigned short size = type.Size();
            if (size > 1) {
                Tuple *low = LoMakeTmpVarReg(type);
                low->reg = RegGetSubReg(Register(1), type.Bits(), 0);
                Tuple *high = LoMakeTmpVarReg(type);
                high->reg = RegGetSubReg(Register(3), type.Bits(), 0);
                Tuple *extend = Tuple::MakeUnary(size != 2 ? 0x1a : 0x70, type, low, dividend, Tuple::InsertBefore, t);
                Tuple::AppendDst(extend, high);
                low = Tuple::ReplaceSrc(t, dividend, low);
                high = Tuple::Copy(high, MEMPOOL_ZERO);
                high->next = low;
                divisor->next = high;
                high->flags |= 0x40;
            } else {
                Tuple *wide = LoMakeTmpVarReg(g_103fa7d0);
                wide->reg = &State()->regTable[33];
                Tuple::MakeUnary(0x19, g_103fa7d0, wide, dividend, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, dividend, wide);
            }
        } else {
            t->opcode = MapOpcode(0x76);
            unsigned short size = type.Size();
            if (size > 1) {
                tagSYM *sym = SymMakeTmpVar(g_103fa7bc);
                Tuple *zero = Tuple::MakeReg(0x4fb, g_103fa7bc, sym, 0);
                zero->reg = Register(3);
                Tuple::MakeInstrNoSrc(0x110, g_103fa7bc, zero, Tuple::InsertBefore, t);
                unsigned long wide = size;
                Tuple *high = Tuple::MakeReg(0x4fb, type, SymMakeEquiv(sym, type, wide, 0), RegGetSubReg(Register(3), Widened(size) * 8, 0));
                high->next = dividend;
                divisor->next = high;
                high->flags |= 0x40;
                Tuple *low = LoMakeTmpVarReg(type);
                low->reg = RegGetSubReg(Register(1), type.Bits(), 0);
                Tuple::MakeUnary(0x13b, type, low, dividend, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, dividend, low);
            } else {
                tagSYM *sym = SymMakeTmpVar(g_103fa7bc);
                Tuple *zero = Tuple::MakeReg(0x4fb, g_103fa7bc, sym, 0);
                zero->reg = Register(1);
                Tuple::MakeInstrNoSrc(0x110, g_103fa7bc, zero, Tuple::InsertBefore, t);
                Tuple::MakeUnary(0x13b, g_103fa7ac,
                                 Tuple::MakeReg(0x4fb, g_103fa7ac, SymMakeEquiv(sym, g_103fa7ac, 1, 0), Register(49)),
                                 dividend, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, dividend,
                                  Tuple::MakeReg(0x4fb, g_103fa7b0, SymMakeEquiv(sym, g_103fa7b0, 2, 0), Register(33)));
            }
        }
    } else {
        if (divisor->kind == 8 && _FMcompare(1, (const s_realt *)divisor->real, &Flzero))
            warning(3, 0x2d3);
        t->opcode = MapOpcode(type.Size() == 4 ? 0x7a : 0x79);
    }
    *out = t;
    return 0;
}

// Not in the original: second callers, without which the link would inline our_abs64 and fix _FMcompare's arguments.
__int64 AbsoluteOf(Tuple *t) { return our_abs64(t->value); }
int IsBelow(unsigned short mask, Tuple *a, Tuple *b) { return _FMcompare(mask, (const s_realt *)a->real, (const s_realt *)b->real); }
