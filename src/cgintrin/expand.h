// What the expansions of the intrinsics share: the instruction tuples, their constructors and the small helpers.
#include "context.h"
#pragma once
#include "symbol.h"
struct tagSYM;
struct tagSYMBOL;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_1 = 1 };
enum TyBaseType { TYBT_UNKNOWN = 0 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };



struct tagBV {
    int field_0;
    unsigned char field_4;
};

typedef void (*Insertion)(Tuple *, Tuple *);

enum {
    KIND_SYM_ADDRESS = 3,                           // the address of a variable
    KIND_INDIR = 6,
    KIND_CONST = 7,
    KIND_SYMSET = 0xb,                              // the variables that a call or a barrier may touch
    KIND_INSTR = 0xe,
    KIND_IS_INSTR = 1                               // in Tuple::flags
};


class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const __int64 Opcode_dope[];
extern const unsigned long SymExtractOpcode[];
// The types of constants and operands; the last but one is the flags'.
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5cc, g_103fa5dc, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa5ec;
extern TupleType g_103fa608, g_103fa614;

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct FlowGraph {
    tagBLOCK *entry;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};

typedef unsigned short wchar16;
#define CGINTRIN_FILE ((const wchar16 *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c")
void __declspec(noreturn) assert(const wchar16 *file, int line);

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned CgiGetSrcPasIndex(Tuple *);
Tuple *CgiLoadPrecolored(unsigned long reg, TupleType, Tuple *value, Tuple *where);
void CgiTransferPAS(Tuple *to, Tuple *from);
void ItfAddPasForTmpVar(tagSYM *);
Tuple *LoAssignResult(Tuple *dst, Tuple *value, Tuple *where);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMOVorLEA(Tuple *);
unsigned long MapOpcode(unsigned long);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
tagSYMBOL *newname(unsigned il, long size, unsigned short flags, tagMEMPOOL, int, unsigned long);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
unsigned SSGetPASIndex(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymMakeUserVar(tagSYMBOL *);

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// An operand the instruction can take as it is, or a temporary with its value.
static __forceinline Tuple *RegisterOrMemory(Tuple *t, Tuple *where)
{
    if (!HasSymbol(t) && t->kind != KIND_INDIR) {
        Tuple *result = LoMakeTmpVarReg(t->type);
        Tuple::MakeUnary(LoMOVorLEA(t), t->type, result, t, Tuple::InsertBefore, where);
        t = result;
    }
    return t;
}
