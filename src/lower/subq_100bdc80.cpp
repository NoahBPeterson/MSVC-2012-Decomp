// LoLowerCall (lower.obj): moves a call's result out of the return register, then lowers its arguments.
#include "accessors.h"
struct tagSYMBOL;
struct tagBLOCK;
struct ThreadState;
enum tagMEMPOOL { MP_HEAP = 0 };
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned pool, unsigned size);
unsigned long MapOpcode(unsigned long opcode);

class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline int BaseType() const { unsigned v = bits; return v >> 12 & 0x1f; }
    // unsigned short: the original copies the size to a register for each of its two uses, one of which is not needed.
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &, const TupleType &);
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
    static Tuple *MakePhysReg(ThreadState *, unsigned long, TupleType);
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

// The compiler's variables of one thread.
struct ThreadState {
    char field_0[0x7ac];
    Tuple *unusedRegTuples;        // 0x7ac
    char field_7b0[0x113f4 - 0x7b0];
    tagSYM *regs;                  // 0x113f4: the symbols of the machine registers
};
extern __declspec(thread) ThreadState tls_0;
CHECKED_READ(regs)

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

__forceinline Tuple *Tuple::MakePhysReg(ThreadState *state, unsigned long number, TupleType type)
{
    tagSYM *sym = &Read_regs(state)[number];
    RegTuple *t = allocateNode<RegTuple>(state->unusedRegTuples);
    // volatile: with it c2 keeps the store of the copied type, which nothing reads, as in the original.
    *(volatile unsigned long *)&t->opcode = 0x4fb;
    t->type = type;
    t->sym = sym;
    t->reg = sym;
    return t;
}

extern TupleType g_103fa7b8;                    // a 32-bit integer
extern TupleType g_103fa7c4, g_103fa7c8, g_103fa7cc, g_103fa7d4, g_103fa7d8, g_103fa7dc, g_103fa7e0, g_103fa7e4;
extern const unsigned char g_1003efe0[];        // the name of this source file

Tuple *LoMakeTmpVarReg(TupleType);
tagSYM *RegGetSubReg(tagSYM *, int, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned long LoMoveOpcode(TupleType);
Tuple *LoMdLoadOprToReg(Tuple *, Tuple *);
void LoProcessArgs(Tuple *);
void LoAddCallScratchRegs(Tuple *);
__declspec(noreturn) void assert(const unsigned char *file, int line);

// The body of 0x100cce90: the compiler sees that it keeps no address.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// The register in which a call returns a value of this type, and the type of the whole register.
static __forceinline tagSYM *ReturnRegister(TupleType type, TupleType &regType)
{
    tagSYM *reg;
    switch (type.BaseType()) {
    case 1:
    case 2:
    case 6:
        reg = &Read_regs(&tls_0)[1];
        regType = g_103fa7b8;
        break;
    case 5:
        reg = &Read_regs(&tls_0)[320];
        regType = g_103fa7d8;
        break;
    case 12:
        if (TupleType::EquivType(type, g_103fa7c4)) {
            reg = &Read_regs(&tls_0)[112];
            regType = g_103fa7c4;
        } else {
            reg = &Read_regs(&tls_0)[144];
            regType = g_103fa7d4;
        }
        break;
    case 13:
        if (TupleType::EquivType(type, g_103fa7c8)) {
            reg = &Read_regs(&tls_0)[112];
            regType = g_103fa7c8;
        } else {
            reg = &Read_regs(&tls_0)[144];
            regType = g_103fa7e0;
        }
        break;
    case 14:
        if (TupleType::EquivType(type, g_103fa7cc)) {
            reg = &Read_regs(&tls_0)[112];
            regType = g_103fa7cc;
        } else {
            reg = &Read_regs(&tls_0)[144];
            regType = g_103fa7e4;
        }
        break;
    case 15:
        reg = &Read_regs(&tls_0)[104];
        regType = g_103fa7dc;
        break;
    default:
        assert(g_1003efe0, 0x8cc);
    }
    return reg;
}

static __forceinline int In(unsigned char kind, int kinds)
{
    int found = 1 << kind & kinds;
    __assume(found >= 0);
    return found;
}

// @ 0x100bdc80 open 87% frame: with frame align pad only the block order and one stack slot differ: the original has reg and the result of RegGetSubReg in the slot of type (-8, with -4 unused). The volatile store of the opcode, needed for the dead store of the copied type, makes c2 take type for live there. A volatile read of p->next instead gives the slots (with cwidth of type's slot 8 and two slot lines), but reloads the type after memset; no reg, spill, recalc or cse line removes that one instruction
Tuple *LoLowerCall(Tuple *call)
{
    ThreadState *state = &tls_0;     // the original keeps its address in a register all through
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
    Tuple::AppendSrc(t, Tuple::MakePhysReg(state, 5, g_103fa7b8));
    return t;
}
