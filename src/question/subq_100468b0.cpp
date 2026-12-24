// The cmov form of a ?: (question.obj): its cost, or the code: both values into registers, then a conditional move.
#include "accessors.h"
CHECKED_READ(kind)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size in bytes, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    int field_14[4];
    tagSYM *sym;                                    // 0x24
    union {
        __int64 value;                              // 0x28: of an integer constant
        void *reg;                                  // 0x28
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    unsigned char condition;                        // 0x3c
    bool unordered;                                 // 0x3d

    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *place);
    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static void InsertBefore(Tuple *place, Tuple *t);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                              // 0x18
};

struct ThreadState {
    char field_8[0xdd08 - 8];
    int forSpeed;                                   // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    char *registers;                                // 0x113f4: the symbols of the registers
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};
extern __declspec(thread) ThreadBlock tls_0;

// Costs; the second of each pair is for forSpeed == 0.
extern const unsigned char g_1000613a[2];           // a constant or a register to load
extern const unsigned char g_1000613c[2];           // the same for a byte
extern const unsigned char g_1000613e[2];           // the pattern itself
extern const unsigned char g_1000614a[2];           // the constant 0
extern const unsigned char TupCCUnsigned[];
extern const unsigned char TupCCInverse[];
extern const int TupCCEncode[];
extern const unsigned long MdCCToCMovccInstr[];
extern TupleType g_103fa834;                        // the type of a whole register

Tuple *LoMakeTmpVarReg(TupleType type);
Tuple *SzoRetypeLeaf(Tuple *t, TupleType type, int);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long, long);
unsigned char LoCorrectRelativeCCForNanCompare(unsigned char condition, Tuple *compare, bool ordered);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline int ForSize()
{
    _ReadWriteBarrier();
    return tls_0.state.forSpeed == 0;
}

// @ 0x100468b0 forced 0,1,2,4,5,6,22,15,19,20,21,7,8,9,26,11,27,30,23,35,25,3,16,17,18,34,13,24,10,12,36,32,28,29,31,33/14; reg _cc$1 cl; reg _base$1 edx; reg _unordered$1 ch; reg _condition$1 edx; reg _t$1 ecx; reg s981 ecx; speed off; counts entry=160 fill
Tuple *QuesTryCMovPattern(Tuple *t, unsigned *cost, int emit)
{
    bool unordered = t->unordered;
    Tuple *condition = t->src;
    Tuple *a = condition->next;
    Tuple *b = a->next;
    Tuple *compare = condition->sym->definition;
    unsigned base = compare->type.BaseType();
    unsigned char cc = t->condition;

    if (base == 2 || base == 5)
        cc = TupCCUnsigned[cc];
    if (a->kind == 3) {
        Tuple *other = a;
        a = b;
        b = other;
        cc = TupCCInverse[cc];
        *(unsigned char *)&unordered ^= 1;
    }
    if (!emit) {
        unsigned total = g_1000613e[ForSize()];
        *cost = total;
        unsigned load = t->type.bits == 1 ? g_1000613c[ForSize()] : g_1000613a[ForSize()];
        if (b->kind == 7)
            *cost = total + (b->value == 0 ? g_1000614a[ForSize()] : load);
        if (a->kind == 7)
            *cost += a->value == 0 ? g_1000614a[ForSize()] : load;
        return 0;
    }

    Tuple *dst = t->dst;
    TupleType type = dst->type;
    if (base == 5)
        cc = LoCorrectRelativeCCForNanCompare(cc, compare, !unordered);
    condition->reg = State()->registers + 0x89e4;
    unsigned long opcode = MdCCToCMovccInstr[TupCCEncode[cc]];
    if (type.Size() == 1) {
        TupleType wide = g_103fa834;
        Tuple *result = LoMakeTmpVarReg(wide);
        Tuple *other = LoMakeTmpVarReg(wide);
        if (Read_kind(b) == 7)
            Tuple::MakeUnary(0x13b, wide, result, SzoRetypeLeaf(b, wide, 0), Tuple::InsertBefore, compare);
        else
            Tuple::MakeUnary(0x160, wide, result, b, Tuple::InsertBefore, compare);
        if (a->kind == 7)
            Tuple::MakeUnary(0x13b, wide, other, SzoRetypeLeaf(a, wide, 0), Tuple::InsertBefore, compare);
        else
            Tuple::MakeUnary(0x160, wide, other, a, Tuple::InsertBefore, compare);
        Tuple *move = Tuple::MakeUnary(opcode, wide, result, other, Tuple::InsertBefore, t);
        Tuple::AppendSrc(move, condition);
        Tuple::AppendSrc(move, result);
        return Tuple::MakeUnary(0x13b, type, dst, Tuple::MakeReg(0x4fb, type, SymMakeEquiv(result->sym, type, 1, 0), 0),
                                Tuple::InsertBefore, t);
    }
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, result, b, Tuple::InsertBefore, compare);
    Tuple *other = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, other, a, Tuple::InsertBefore, compare);
    Tuple *move = Tuple::MakeUnary(opcode, type, result, other, Tuple::InsertBefore, t);
    Tuple::AppendSrc(move, condition);
    Tuple::AppendSrc(move, result);
    return Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertBefore, t);
}
