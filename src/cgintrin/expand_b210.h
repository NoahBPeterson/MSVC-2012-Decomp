// What the expansions of whole intrinsics use: CgiMemcmpLoop, CgiMemcmp, CgiUnrollBlockIntrin and CgiExpandMMIntrin.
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
// The types of constants, operands and the flags (g_103fa608).
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5dc, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa608;

tagSYMBOL *newlabel();
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetSrcNPasIndex(Tuple *, int);
unsigned MscGetDstPasIndex(Tuple *);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *CgiEnsureAlignedArg(Tuple *def, Tuple *arg);
extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);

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

CHECKED_READ(def)

static __forceinline int IsWvm()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->optimizing;
}

// Reads the kind into a register before the compare.
static __forceinline int IsKind(Tuple *t, int wanted)
{
    unsigned char kind = t->kind;
    return kind == wanted;
}
