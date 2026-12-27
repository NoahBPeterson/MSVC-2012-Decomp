// LoLowerCall (lower.obj): moves a call's result out of the return register, then lowers its arguments.
#include "accessors.h"
#include "context.h"
struct tagSYMBOL;
struct tagBLOCK;
CContext;
enum tagMEMPOOL { MP_HEAP = 0 };
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned pool, unsigned size);
unsigned long MapOpcode(unsigned long opcode);

struct CContext;
class Tuple;
class TupleType;
static __forceinline Tuple *PhysReg(CContext *state, unsigned long op, unsigned long number, TupleType type);
enum TyBaseType { TyInt = 1 };
enum TyFEAlign { TyAlignDefault };
class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline int BaseType() const { unsigned v = bits; return v >> 12 & 0x1f; }
    // unsigned short: the original copies the size to a register for each of its two uses, one of which is not needed.
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    // noalias: it keeps neither address, as the original's whole-program link knew.
    __declspec(noalias) static bool EquivType(const TupleType &, const TupleType &);
private:
    friend Tuple *PhysReg(CContext *, unsigned long, unsigned long, TupleType);
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[100];
};

class Tuple {
    static void *__fastcall operator new(unsigned, tagMEMPOOL);
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char allocationFlags; // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    unsigned field_14;
    Tuple *prev;                   // 0x18
    unsigned field_1c;
    unsigned field_20;
    __forceinline Tuple() {}
    __forceinline Tuple(int k) { kind = (unsigned char)k; }

    static Tuple *MakeReg(unsigned long, const TupleType &, tagSYM *, tagSYM *);
    static Tuple *MakePhysReg(CContext *, unsigned long, unsigned long, TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
};

class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                   // 0x24
    tagSYM *reg;                   // 0x28
    __forceinline RegTuple() : Tuple(1) {}
};

class OpTuple : public Tuple {
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
};

CHECKED_READ(registers)

template<class T> __forceinline T *allocateNode(Tuple *&list)
{
    Tuple *p = list;
    if (p) {
        list = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

__forceinline Tuple *Tuple::MakeReg(unsigned long opcode, const TupleType &type, tagSYM *sym, tagSYM *reg)
{
    RegTuple *t = new(MP_HEAP) RegTuple;
    t->opcode = MapOpcode(opcode);
    t->sym = sym;
    t->reg = reg;
    t->type = type;
    return t;
}

__forceinline Tuple *Tuple::MakePhysReg(CContext *state, unsigned long op, unsigned long number, TupleType type)
{
    tagSYM *sym = &Read_registers(state)[number];
    RegTuple *t = allocateNode<RegTuple>(state->freeTuples[0x2c]);
    t->opcode = op;
    t->type = type;
    t->sym = sym;
    t->reg = sym;
    return t;
}

extern TupleType g_103fa7b8;                    // a 32-bit integer
extern TupleType g_103fa7c4, g_103fa7c8, g_103fa7cc, g_103fa7d4, g_103fa7d8, g_103fa7dc, g_103fa7e0, g_103fa7e4;

Tuple *LoMakeTmpVarReg(TupleType);
tagSYM *RegGetSubReg(tagSYM *, int, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned long LoMoveOpcode(TupleType);
Tuple *LoMdLoadOprToReg(Tuple *, Tuple *);
void LoProcessArgs(Tuple *);
void LoAddCallScratchRegs(Tuple *);
__declspec(noreturn) void assert(const unsigned short *file, int line);

// The register in which a call returns a value of this type, and the type of the whole register.
static __forceinline tagSYM *ReturnRegister(TupleType type, TupleType &regType)
{
    tagSYM *reg;
    switch (type.BaseType()) {
    case 1:
    case 2:
    case 6:
        reg = &Read_registers(&tlsContext)[1];
        regType = g_103fa7b8;
        break;
    case 5:
        reg = &Read_registers(&tlsContext)[320];
        regType = g_103fa7d8;
        break;
    case 12:
        if (TupleType::EquivType(type, g_103fa7c4)) {
            regType = g_103fa7c4;
            reg = &tlsContext.registers[112];
        } else {
            regType = g_103fa7d4;
            reg = &tlsContext.registers[144];
        }
        break;
    case 13:
        if (TupleType::EquivType(type, g_103fa7c8)) {
            regType = g_103fa7c8;
            reg = &tlsContext.registers[112];
        } else {
            regType = g_103fa7e0;
            reg = &tlsContext.registers[144];
        }
        break;
    case 14:
        if (TupleType::EquivType(type, g_103fa7cc)) {
            regType = g_103fa7cc;
            reg = &tlsContext.registers[112];
        } else {
            regType = g_103fa7e4;
            reg = &tlsContext.registers[144];
        }
        break;
    case 15:
        reg = &Read_registers(&tlsContext)[104];
        regType = g_103fa7dc;
        break;
    default:
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\lower.c", 0x8cc);
    }
    return reg;
}

// The original stores the type to the stack and never reads it there. c2 keeps such a store when the address goes to a
// function, also from a branch it later folds away. The check is a guess that does this; for a constant opcode it leaves
// no code.
static __forceinline Tuple *PhysReg(CContext *state, unsigned long op, unsigned long number, TupleType type)
{
    if (op == 0)
        type.Init(TyInt, 4, TyAlignDefault);
    return Tuple::MakePhysReg(state, op, number, type);
}

static __forceinline int In(unsigned char kind, int kinds)
{
    int found = 1 << kind & kinds;
    __assume(found >= 0);
    return found;
}

// @ 0x100bdc80 forced 0,1,2,3,4,5,10,27,28,30,31,33,34,36,35,6,9,7,8,15,23,25,26,29/11,12,24,13,14,16,17,19,18,20,21,22,32; frame align pad; cwidth $T4325 8
Tuple *LoLowerCall(Tuple *call)
{
    CContext *state = &tlsContext;     // the original keeps its address in a register all through
    OpTuple *t = (OpTuple *)call;
    t->opcode = 0x18;
    Tuple *result = t->dst;
    if (result != 0 && In(result->kind, 6)) {
        TupleType type = result->type;
        TupleType regType;
        tagSYM *reg = ReturnRegister(type, regType);
        RegTuple *tmp = (RegTuple *)LoMakeTmpVarReg(regType);
        tmp->reg = reg;
        Tuple::MakeUnary(LoMoveOpcode(type), type, result,
                         Tuple::MakeReg(0x4fb, type, SymMakeEquiv(tmp->sym, type, type.Size(), 0), RegGetSubReg(reg, type.Size() * 8, 0)),
                         Tuple::InsertAfter, t);
        Tuple::ReplaceAndUnlinkDst(t, result, tmp);
        Tuple::Free(result);
    }
    if (t->src->kind == 3)
        LoMdLoadOprToReg(t, t->src);
    LoProcessArgs(t);
    LoAddCallScratchRegs(t);
    Tuple::AppendSrc(t, PhysReg(state, 0x4fb, 5, g_103fa7b8));
    return t;
}
