// What the expansions of the block intrinsics (memcpy, memset and the counted moves and fills) use: tuples, types and
// the functions that make them.
#pragma once
#include "symbol.h"
#include "accessors.h"
#include "context.h"

struct tagSYMBOL;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { IntegerType = 1, UnsignedType = 2, XmmType = 0xc };
enum TyFEAlign { DefaultAlign = 0 };


#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short labelFlags;                     // 0x47
};
#pragma pack(pop)

// Tuple::kind
enum { KIND_VAR = 3, KIND_CONST = 7 };
typedef void (*Insertion)(Tuple *, Tuple *);


extern const unsigned long SymExtractOpcode[];
extern TupleType g_103fa5c4, g_103fa5cc, g_103fa5dc, g_103fa5e8, g_103fa608;

struct tagMOD {
    char field_0[0x363];
    unsigned char fastUnaligned;                   // 0x363: the target moves unaligned XMM data fast
};

int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *, Tuple **const args);
int CgiGetBlockIntrinArgAlign(Tuple *, Tuple *, int, int);
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
Tuple *CgiSetupRepeatedPatternForBlockInit(Tuple *, TupleType, Tuple *where);
Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **const args);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoLowerCall(Tuple *);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMoveOpcode(TupleType);
unsigned long LoUnalignedMoveOpcode(TupleType);
__declspec(noalias) int MscCheckForLargeTypeCoverage(tagSYM *, int *);  // noalias: as for Init
unsigned MscGetDstPasIndex(Tuple *);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned long PpZeroExtendPeepGetOpCode(int size);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymMakeTmpVar(TupleType);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYMBOL *libentry(const char *name, int, unsigned long);
tagSYMBOL *newlabel();

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// The size of the elements that a counted move or fill counts. The assertion keeps the unsigned read apart from the
// extension, as in the original.
static __forceinline int ElementSize(Tuple *instr)
{
    unsigned short size = instr->elementSize;
    __assume(instr != 0);
    return (short)size;
}

CHECKED_READ(value)
