// The setcc form of a ?: (question.obj): its cost, or the code: the flag as 0 or 1, then arithmetic that makes the two
// values of it.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "accessors.h"
CHECKED_READ(kind)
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
    int field_14[2];
    unsigned scale : 4;                             // 0x1c: of an address, as a shift
    unsigned field_1c_4 : 28;
    int field_20;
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
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert,
                             Tuple *place);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index);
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
extern const unsigned char g_10006114[][2];         // the instructions of each pattern
extern const unsigned char g_1000613a[2];           // a constant or a register to load
extern const unsigned char g_1000613c[2];           // the same for a byte
extern const unsigned char g_1000614a[2];           // the constant 0
extern const unsigned long g_10012710[];            // the opcode a pattern ends with
struct SmallPair {
    unsigned short pattern;
    unsigned short exchange;
};
extern const SmallPair g_100126d0[4][4];            // the pattern of two values from -1 to 2
extern const unsigned char TupCCUnsigned[];
extern const unsigned char TupCCInverse[];
extern const int TupCCEncode[];
extern const unsigned long MdCCToSetccInstr[];
extern TupleType g_103fa838;                        // the type of a byte register

Tuple *LoMakeTmpVarReg(TupleType type);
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

// @ 0x10045940 open 79% regalloc: every block is there and the original has frame align on; it uses 0xfff, 3 and 4 as immediates and shares only the constant 1, this build keeps 0xfff and 4 in stack slots; with frame align on, pattern and t forced to ebx and result to edi about 240 instructions still differ; the original also branches where `exchange` is set for pattern 5 (a barrier there gives the branch but no closer code)
Tuple *QuesTrySetCCPattern(Tuple *t, unsigned *cost, int emit)
{
    Tuple *condition = t->src;
    bool unordered = t->unordered;
    Tuple *compare = condition->sym->definition;
    Tuple *a = condition->next;
    Tuple *b = a->next;
    Tuple *dst = t->dst;
    TupleType type = dst->type;
    unsigned char cc = t->condition;
    unsigned base = compare->type.BaseType();
    __int64 valueA, valueB, difference;
    int pattern;
    int exchange;

    if (base == 2 || base == 5)
        cc = TupCCUnsigned[cc];
    unsigned char kindA = a->kind, kindB;
    if (kindA == 7 && (kindB = Read_kind(b)) == kindA) {
        valueA = a->value;
        valueB = b->value;
        pattern = 0;
        if (valueA >= -1 && valueA <= 2 && valueB >= -1 && valueB <= 2) {
            pattern = g_100126d0[(int)valueA + 1][(int)valueB + 1].pattern;
            exchange = g_100126d0[(int)valueA + 1][(int)valueB + 1].exchange;
        }
        if (pattern == 0) {
            difference = valueA - valueB;
            __int64 distance;
            if (difference < 0) {
                distance = -difference;
            } else {
                _ReadWriteBarrier();                    // keeps the branch
                distance = difference;
            }
            if (distance == 1) {
                pattern = 4;
                // The two ends of the range are neighbours too.
                if (valueB > valueA && !(valueB == 0x7fffffffffffffff && valueA == 0x8000000000000000)
                    || valueA == 0x7fffffffffffffff && valueB == 0x8000000000000000)
                    exchange = 1;
                else
                    exchange = 0;
            } else if (valueA == 0 || valueB == 0) {
                pattern = 5;
                // The original does mix the halves of the two values here.
                if (((unsigned)valueB | (unsigned)(valueA >> 32)) == 0)
                    exchange = 1;
                else
                    exchange = 0;
            } else {
                exchange = 0;
                if (distance >= 1 && distance <= 8 && (distance & (distance - 1)) == 0 && t->type.Size() >= 4) {
                    pattern = 8;
                    if (difference < 0) {
                        cc = TupCCInverse[cc];
                        *(unsigned char *)&unordered ^= 1;
                    }
                } else {
                    pattern = 7;
                }
            }
        }
    } else if (kindA != 7 && (kindB = Read_kind(b)) == 7 && b->value == 0) {
        pattern = 5;
        exchange = 1;
    } else if ((kindB = Read_kind(b), kindA == 7) && kindB != 7 && a->value == 0) {
        pattern = 5;
        exchange = 0;
    } else {
        *cost = 500;
        return 0;
    }

    int isByte = dst->type.Size() == 1;
    if (!emit) {
        unsigned total = g_10006114[pattern][ForSize()];
        if (pattern == 0x18)
            total += (g_1000613a[ForSize()] - g_1000613c[ForSize()]) * (isByte == 0);
        else if (!isByte)
            total += g_1000614a[ForSize()];
        if (ForSize()) {
            if (kindA == 7 && a->value != 0 && kindB == 7 && b->value != 0 && type.Size() >= 4) {
                if (pattern >= 1 && pattern <= 4)
                    total -= type.Size();
                else if (type.Size() == 8 && g_10012710[pattern] == 3)
                    total += g_1000613a[ForSize()];
            }
        }
        *cost = total;
        return 0;
    }

    if (exchange) {
        Tuple *other = a;
        a = b;
        b = other;
        cc = TupCCInverse[cc];
        *(unsigned char *)&unordered ^= 1;
    }
    if (base == 5)
        cc = LoCorrectRelativeCCForNanCompare(cc, compare, !unordered);
    condition->reg = State()->registers + 0x89e4;
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(MdCCToSetccInstr[TupCCEncode[cc]], g_103fa838,
                     Tuple::MakeReg(0x4fb, g_103fa838, SymMakeEquiv(result->sym, g_103fa838, 1, 0), 0), condition,
                     Tuple::InsertBefore, t);
    if (!isByte)
        Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, compare);

    switch (pattern) {
    case 1:
    case 4:
        Tuple::MakeBinary(g_10012710[pattern], type, result, result, b, Tuple::InsertBefore, t);
        break;
    case 2:
    case 3:
        Tuple::MakeBinary(g_10012710[pattern], type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        break;
    case 5:
        Tuple::MakeBinary(0x29e, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        Tuple::MakeBinary(0xa, type, result, result, b, Tuple::InsertBefore, t);
        break;
    case 7:
        Tuple::MakeBinary(0x29e, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, t);
        Tuple::MakeBinary(0xa, type, result, result, Tuple::MakeIntConst(type, valueB - valueA), Tuple::InsertBefore, t);
        Tuple::MakeBinary(3, type, result, result, a, Tuple::InsertBefore, t);
        break;
    case 8: {
        __int64 offset;
        if (difference < 0) {
            offset = valueA;
            difference = -difference;
        } else {
            offset = valueB;
        }
        Tuple *address = Tuple::MakeEa(0x501, type, 0, (long)offset, 0, result);
        __int64 shift = difference >= 8 ? 3 : difference >> 1;
        address->scale = (unsigned char)shift;
        return Tuple::MakeUnary(0x114, type, dst, address, Tuple::InsertBefore, t);
    }
    }
    return Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertBefore, t);
}
