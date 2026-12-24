// Choose the opcode of the move (or lea) that brings an operand into a register.
#include "accessors.h"

class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;         // 0x08
    char field_9[0x27];
    unsigned char alignment;       // 0x30: log2 + 1, or 0
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    char field_d[3];
    TupleType type;                // 0x10
    char field_14[0x10];
    tagSYM *sym;                   // 0x24
    char field_28[0x14];
    unsigned char alignment;       // 0x3c: log2 + 1
};

CHECKED_READ(sym)
CHECKED_READ(storage)
CHECKED_READ(kind)

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4;

unsigned long LoMoveOpcode(TupleType type);
unsigned long LoUnalignedMoveOpcode(TupleType type);

extern const int Vex_Opcodes[];

struct MachineOptions {
    char field_0[0x364];
    unsigned char useVex;          // 0x364
};
struct ThreadState {
    char field_0[0x848];
    MachineOptions *options;       // 0x850 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

static __forceinline unsigned long MapVex(unsigned long op)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->options->useVex)
        op = Vex_Opcodes[op];
    return op;
}

// What LoMoveOpcode (opcodes.cpp) does; the original has it inlined here.
static __forceinline unsigned long MoveOpcode(TupleType type)
{
    unsigned long op;
    switch (type.BaseType()) {
    case 5:
        if (type.Size() == 4)
            op = 0x159;
        else
            op = 0x154;
        break;
    case 12:
        if ((type.bits & 0xfff) == 0x10)
            op = 0x13d;
        else if ((type.bits & 0xfff) == 4)
            op = 0x159;
        else if ((type.bits & 0xfff) == 8)
            op = 0x154;
        else
            return 0x327;
        break;
    case 13:
        if ((type.bits & 0xfff) == 0x10)
            op = 0x13c;
        else if ((type.bits & 0xfff) == 8)
            op = 0x154;
        else
            return 0x326;
        break;
    case 14:
        if ((type.bits & 0xfff) == 4)
            op = 0x13e;
        else if ((type.bits & 0xfff) == 0x10)
            op = 0x142;
        else if ((type.bits & 0xfff) == 8)
            op = 0x151;
        else
            return 0x32a;
        break;
    case 15:
        if (type.Size() != 4)
            op = 0x151;
        else
            op = 0x13e;
        return op;
    default:
        return 0x13b;
    }
    return MapVex(op);
}

// An operand whose value is wanted, not its address.
static __forceinline bool IsValue(Tuple *t)
{
    return Read_kind(t) == 7 || Read_kind(t) == 4 || Read_kind(t) == 3 && t->opcode != 0x4fc
        || Read_kind(t) == 5 && (t->opcode == 0x502 || t->opcode == 0x503);
}

static __forceinline bool IsInMemory(Tuple *t)
{
    return Read_sym(t)->storage == 4 || Read_sym(t)->storage == 5 || Read_sym(t)->storage == 3 || Read_sym(t)->storage == 6;
}

// @ 0x10146e50 forced 0,6,14,20,26,27,28,29,30,31,54,55,21,24,25,23,15,18,19,1,2,3,4,16,17,51,52,7,8,9,11,12,13,5,33,34,35,36,40,41,44,45,46,47,37,38,42,49,22,39,43/10,32,48,50,53; reg _state$1 eax; reg t498 eax; order 4 5 < 4
unsigned long LoMOVorLEA(Tuple *t)
{
    if (Read_kind(t) == 3 && IsInMemory(t))
        return 0x114;
    if (Read_kind(t) == 5 && !IsValue(t))
        return 0x114;

    TupleType type = t->type;
    unsigned char alignment;
    if (Read_kind(t) == 6) {
        if (!tls_dcf4 || FWvmSafe)
            return LoUnalignedMoveOpcode(type);
        alignment = t->alignment;
    } else if (Read_kind(t) == 2) {
        alignment = t->sym->alignment;
        if (!alignment)
            return LoMoveOpcode(type);
    } else {
        return MoveOpcode(type);
    }
    if ((unsigned long)(1ui64 << (unsigned char)(alignment - 1)) >= (type.bits & 0xfff))
        return LoMoveOpcode(type);
    return LoUnalignedMoveOpcode(type);
}
