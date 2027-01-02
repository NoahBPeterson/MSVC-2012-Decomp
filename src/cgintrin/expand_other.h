// What the expansions in other.cpp use: tuples, types, symbols and the functions that make them.
#pragma once
#include "symbol.h"
#include "accessors.h"
#include "context.h"
typedef unsigned short wchar16;
struct tagSYM;
class Tuple;

enum TyBaseType { TyPointer = 0, TyInteger = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };
struct tagSYMBOL;

struct tagFUNC {
    char field_0[0xe8];
    unsigned flags_e8;
};
typedef void (*Insertion)(Tuple *, Tuple *);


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

// What each intrinsic is, by its number.
struct tagINTRINOPCODEMAP {
    unsigned opcode;
    unsigned flags;                 // 0x400: the operands change places; 0x2c800: info is a type
    unsigned info;                  // a TupleType or, for a comparison, its condition
};
extern tagINTRINOPCODEMAP IntrinOpcodeMap[];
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
