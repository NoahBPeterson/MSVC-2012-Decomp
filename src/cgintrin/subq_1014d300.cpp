// The fill operand of an XMM memset: a byte repeated over a register.
#include "accessors.h"

class Tuple;
struct tagSYM {
    char field_0[0x64];
};
class TupleType {
public:
    unsigned bits;                                 // bits 0..11: the size
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    bool operator==(const TupleType &other) const { return bits == other.bits; }
    bool operator!=(const TupleType &other) const { return bits != other.bits; }
};

enum { KIND_CONST = 7 };                           // Tuple::kind
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    char field_14[0x14];
    union {
        tagSYM *reg;                               // 0x28
        unsigned __int64 value;
    };

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
};

extern TupleType g_103fa5dc, g_103fa5e0, g_103fa5e8, g_103fa5ec;

// The thread's state from its byte 8 on.
struct ThreadState {
    char field_0[0x113ec];
    tagSYM *registers;                             // 0x113f4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

CHECKED_READ(value)

// @ 0x1014d300 forced 0,1,7,13,2,3,4,5,6/8,9,10,11,12; frame align on
Tuple *CgiSetupXVal(TupleType type, Tuple *fill, Tuple *instr)
{
    Tuple *result;
    if (fill->kind == KIND_CONST) {
        unsigned __int64 value = Read_value(fill) & 0xff;
        if (value != 0) {
            __int64 repeated = 0;
            int bits = type.Size() * 8;
            for (int shift = 0; shift < bits; shift += 8)
                repeated += value << shift;
            result = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, repeated), Tuple::InsertBefore, instr);
        } else {
            result = LoMakeTmpVarReg(g_103fa5e8);
            Tuple::MakeInstrNoSrc(0x110, g_103fa5e8, result, Tuple::InsertBefore, instr);
        }
    } else {
        result = LoMakeTmpVarReg(type);
        result->reg = RegGetSubReg(State()->registers + 1, type.Size() * 8, 0);
        if (type == g_103fa5e8) {
            Tuple::MakeUnary(0x160, g_103fa5e8, result, LoForceOprToType(fill, g_103fa5dc, instr),
                             Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x163, g_103fa5e8, result, Tuple::MakeIntConst(g_103fa5e8, 0x0101010101010101),
                              result, Tuple::InsertBefore, instr);
        } else {
            Tuple *part = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(0x160, type, result, LoForceOprToType(fill, g_103fa5dc, instr), Tuple::InsertBefore,
                             instr);
            if (type == g_103fa5dc)
                return result;
            Tuple::MakeUnary(0x13b, type, part, result, Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x288, type, result, result, Tuple::MakeIntConst(g_103fa5dc, 8),
                              Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x16d, type, result, result, part, Tuple::InsertBefore, instr);
            if (type == g_103fa5e0)
                return result;
            Tuple::MakeUnary(0x13b, type, part, result, Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x288, type, result, result, Tuple::MakeIntConst(g_103fa5dc, 16),
                              Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x16d, type, result, result, part, Tuple::InsertBefore, instr);
            // Both ways end here; the original still loads the type for a test like this one.
            if (type == g_103fa5ec)
                return result;
        }
    }
    return result;
}
