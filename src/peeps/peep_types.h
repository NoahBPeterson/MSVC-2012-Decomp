// The layouts and callees that the SSA peepholes share, declared as the public names of c2.dll give them.
#pragma once
#include "symbol.h"
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;


enum {
    KIND_SYM = 3,
    KIND_INDIR = 6,
    KIND_CONST = 7,
};


// A symbol; those of the lists behind tls_1152c and tls_11534 are 0x64 bytes each.

struct tagSYMCHUNK {
    tagSYMCHUNK *next;
    tagSYM *end;
    int field_8;
    tagSYM syms[1];                 // 0x0c
};

struct tagSYMTABLE {
    int field_0[4];
    tagSYMCHUNK *chunks;            // 0x10
};

struct tagBLOCK {
    int field_0[7];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    int field_0[2];
    tagBLOCKLIST *blocks;           // 0x08
    int field_c[15];
    int firstLine;                  // 0x48
};

struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;
extern const unsigned long SymExtractOpcode[];

unsigned long MapOpcode(unsigned long opcode);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char condition);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *SymMakeTmpVar(TupleType type);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
int MscCanReplaceMemWithReg(Tuple *t, Tuple *mem, tagSYM *sym, int);
int ItfPartialInterf(Tuple *a, Tuple *b);

int PpDstUsedInAddr(Tuple *t);
Tuple *PpIs1ShiftLeft(Tuple *t, Tuple *limit, Tuple **out, Tuple **sequence, int *count);
void PpNullUseTup(Tuple *t);
tagTUPLIST *PpAllocateTuplist(tagTUPLIST **freeList);
int PpAddrFold(Tuple *t);
void PpCreateSegOff(Tuple *t);
int PpExpandAddrMov(Tuple *t);
void PpEliminateMoves(Tuple *t);
void PpCommutativePeep(Tuple *t);
void PpLengthenImmeds(Tuple *t);
Tuple *PpZeroExtendPeep(Tuple *t);
int PpGenBitTest(Tuple *t, Tuple **next);
Tuple *PpExtraCompare(Tuple *t, tagSYM **sym, int, int, int *);
void PpGatherInfo(tagFUNC *func);
void PpOptimizeGlobalAddrs(tagFUNC *func);
void PpLocalCSE(tagFUNC *func);

// Whether a leaf is a register or symbol, or a memory reference. The mask stays in a variable: the original keeps
// the `and` instead of a `test`.
static __forceinline int IsRegOrSym(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsPowerOf2(unsigned __int64 value)
{
    return value > 0 && (value & (value - 1)) == 0;
}
