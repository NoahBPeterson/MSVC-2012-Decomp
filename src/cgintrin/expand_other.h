// What the expansions in other.cpp use: tuples, types, symbols and the functions that make them.
#pragma once
#include "accessors.h"
typedef unsigned short wchar16;
struct tagSYM;
class Tuple;

enum TyBaseType { TyPointer = 0, TyInteger = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };
struct tagSYMBOL;

class TupleType {
    // noalias: the original was linked as a whole program, so the compiler knew that Init keeps no pointer to the type.
    __declspec(noalias) void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TyAlignDefault); }
    TyBaseType BaseType() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    int IsCompatibleWith(TupleType) const;
    static bool EquivType(const TupleType &, const TupleType &);
};
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    char field_9[2];
    unsigned char field_b;
    tagSYM *root;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *def;
    char field_1c[8];
    long size;
    long offset;
    char field_2c[4];
    unsigned char alignment;                        // log2 of the bytes, plus one
    char field_31[0x33];
};
struct tagFUNC {
    char field_0[0xe8];
    unsigned flags_e8;
};
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union {
        unsigned memFlags;
        struct {
            unsigned scale : 4;                     // log2 of what the index is multiplied with
            unsigned : 4;
            unsigned isVolatile : 1;
        };
    };
    int line;
    union {
        tagSYM *sym;
        unsigned pas;                               // of a symbol set: its index
        tagSYMBOL *target;                          // of a branch's label operand
    };
    union {
        struct { tagSYM *reg; union { tagSYM *indirect; tagSYMBOL *label; }; };
        __int64 value;
        struct { int valueLow, valueHigh; };
    };
    Tuple *src;
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static void ChangeToExtract(Tuple *);
    static Tuple *PrependDst(Tuple *t, Tuple *leaf);
    static Tuple *PrependSrc(Tuple *t, Tuple *leaf);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *, Tuple *, Insertion,
                             Tuple *where);
    static void RemoveBranch(Tuple *);
    static Tuple *MakeInstr(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeTmpInstrNoSrc(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned,
                            unsigned char);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Insertion,
                               Tuple *where);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakePhysRegTmpReg(unsigned long, TupleType);
    static Tuple *MakePhysRegTmpVar(unsigned long, TupleType);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;
    char field_3b[0xc];
    unsigned short flags_47;
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
extern AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;
// The types of constants, operands and the flags (g_103fa608).
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5cc, g_103fa5d4, g_103fa5dc, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa5ec, g_103fa608;

struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;
};

// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0xdc98];
    TupleType addressType;
    char field_dc9c[0x28];
    tagFUNC *function;
    char field_dcc8[0x24];
    int field_dcec;
    char field_dcf0[0x36fc];
    tagSYM *registers;
};
extern __declspec(thread) char tls_8[];
// The same, from the start of the thread's block.
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
extern __declspec(thread) char tls_0[];
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) tagSYM *tls_113f4; // the machine registers, as ThreadState::registers

extern __declspec(thread) tagMOD *tls_850;

// What each intrinsic is, by its number.
struct IntrinsicInfo {
    unsigned flags;
    TupleType elementType;
    unsigned field_8;
};
extern const IntrinsicInfo g_102faf5c[];
extern const int Vex_Opcodes[];

void __declspec(noreturn) assert(const wchar16 *file, int line);
void __cdecl error(int, ...);
void CgiTransferDestinationPAS(Tuple *to, Tuple *from);
void CgiTransferSourcePAS(Tuple *to, Tuple *from);
void CgiTransferPAS(Tuple *to, Tuple *from);
Tuple *CgiLoadPrecolored(unsigned long reg, TupleType, Tuple *value, Tuple *where);
Tuple *CgiExpandMMIntrin(Tuple *instr, int count, Tuple **const args);
Tuple *CgiGetConstArg(Tuple *instr, Tuple *arg);
int CgiHasAnyConstantArg(Tuple *instr, int count, Tuple **const args);
void CgiMMCombineConstantArgs(Tuple *instr, int count, Tuple **const args, int reversed);
void CgiReverseArgs(Tuple **const args, int count);
Tuple *CgiEnsureAlignedArg(Tuple *def, Tuple *arg);
void CgiAddPrefetchWForLockCmpXchg(Tuple *instr, Tuple **args);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYMBOL *newlabel();
unsigned MscGetSrcNPasIndex(Tuple *, int);
Tuple *CgiGenIndirectionResult(Tuple *, TupleType, Tuple *where, int);
Tuple *CgiWriteCR(unsigned long reg, Tuple *instr, Tuple **args);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoAssignResult(Tuple *dst, Tuple *value, Tuple *where);
unsigned long LoMOVorLEA(Tuple *);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
tagSYM *SymMakeTmpVar(TupleType);
extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);

// Whether the operand has one of the scalar integer or pointer types. The mask stays a value, not a test.
static __forceinline int IsScalar(Tuple *t)
{
    int mask = (1 << (t->type.bits >> 12 & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(dst)
CHECKED_READ(sym)
CHECKED_READ(reg)
CHECKED_READ(intrinNum)

// The size of a type, read through an accessor like the fields above.
static __forceinline unsigned SizeOf(const TupleType &type)
{
    __assume(&type != 0);
    return type.bits & 0xfff;
}

// Reads the kind into a register before the compare, as the original does nearly everywhere.
static __forceinline int IsKind(Tuple *t, int wanted)
{
    unsigned char kind = t->kind;
    return kind == wanted;
}

static __forceinline unsigned PasOfSymSet(Tuple *set)
{
    return set ? set->pas : 1;
}

static __forceinline Tuple *FindSymSet(Tuple *leaf)
{
    for (; leaf; leaf = leaf->next)
        if (IsKind(leaf, 0xb))
            return leaf;
    return leaf;    // 0: written this way the original's second null test stays
}

// The alias set that the instruction's symbol set names, or 1.
static __forceinline unsigned DestinationPas(Tuple *instr)
{
    return PasOfSymSet(FindSymSet(instr->dst));
}

static __forceinline int IsZero(Tuple *t)
{
    return IsKind(t, 7) && !t->valueLow && !t->valueHigh;
}
