// Internal declarations shared by the loop optimiser sources in this directory.
// Nothing here comes from Microsoft: the layouts are the offsets read off the
// disassembly of 17.00.61030, and the callees are the public names in that image.
#pragma once
#include "tuple.h"
#include "context.h"

struct tagBV;
struct tagBLOCK;
struct tagFUNC;
struct tagLOOP;
struct tagGOPTLIST;
struct tagSBVNEXTPOS {           // an iterator over the bits of a sparse bit vector
    void *node;
    unsigned bits[2];
};
struct IVCombineData;

#pragma pack(push, 1)

// The part of a symbol the loop optimiser touches. field_3a holds the
// induction-variable/region-constant flag bits, field_5c/60 the use lists.
struct tagSYM {
    unsigned bits;                  // 0x00
    void *field_4;                  // 0x04
    unsigned short field_8;         // 0x08
    unsigned char field_a;          // 0x0a
    unsigned char field_b;          // 0x0b
    void *field_c;                  // 0x0c
    void *field_10;                 // 0x10
    void *field_14;                 // 0x14
    void *field_18;                 // 0x18
    void *field_1c;                 // 0x1c
    unsigned field_20;              // 0x20
    void *field_24;                 // 0x24
    void *field_28;                 // 0x28
    void *field_2c;                 // 0x2c
    void *field_30;                 // 0x30
    void *field_34;                 // 0x34
    char field_38[2];               // 0x38
    unsigned short field_3a;        // 0x3a
    char field_3c[0x20];            // 0x3c..0x5b
    void *field_5c;                 // 0x5c  uses of the symbol
    void *field_60;                 // 0x60  list the walk visits
};

struct tagBLOCK {
    tagBLOCK *field_0;              // 0x00 next block
    void *field_4;                  // 0x04
    Tuple *field_8;                 // 0x08
    void *field_c;                  // 0x0c
    void *field_10;                 // 0x10
    void *field_14;                 // 0x14
    void *field_18;                 // 0x18
    Tuple *field_1c;                // 0x1c first instruction
    Tuple *field_20;                // 0x20 last instruction
    char field_24[0x88];            // 0x24..0xab
    tagLOOP *field_ac;              // 0xac owner
};

struct tagLOOP {
    tagLOOP *field_0;               // 0x00 next loop
    tagBLOCK *field_4;              // 0x04 nested loop / block list
    void *field_8[1];               // 0x08
    tagBLOCK *field_c;              // 0x0c header block
    void *field_10;                 // 0x10 header-ish
    tagBLOCK *field_14;             // 0x14 first block
    tagBLOCK *field_18;             // 0x18 last block
    void *field_1c[3];              // 0x1c
    tagBLOCK *field_28;             // 0x28
    char field_2c[0x14];            // 0x2c..0x3f
    tagFUNC *field_40;              // 0x40
};

struct tagFUNC {
    tagBLOCK *field_0;
    tagBLOCK *field_4;              // 0x04 first block
    void *field_8;
    tagBLOCK *field_c;              // 0x0c
    void *field_10;
    tagBLOCK *field_14;             // 0x14
    tagBLOCK *field_18;             // 0x18
    char field_1c[0x2c];            // 0x1c..0x47
    int field_48;                   // 0x48
};

#pragma pack(pop)

// Callees. Signatures are the minimum needed to compile the call sites.
void HshRemoveInductionVariables();
tagSYM *SymKeyToSym(unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvFreeList(tagBV *);
void GoptListTerm();
void LoptCalcTerm();
void LoptScratchTerm();
void Free(void *);

void GoptOptimizeBlock(tagBLOCK *);
int LoptDeadStores(tagLOOP *, tagFUNC *, int);
int LoptIsInductionVariable(Tuple *);
int LoptIsRegionConstant(Tuple *);
int LoptCanWidenInductionVariable(Tuple *);
int LoptRegionConstRequiresReg(Tuple *);

Tuple *LoptCalcRegionConstantValue(Tuple *, tagFUNC *, tagLOOP *);
Tuple *LoptGetRegionConstantValue(Tuple *, tagFUNC *, tagLOOP *);
int IsCompatibleWith(void *, Tuple *);
int OvAddOverflowed(void *, __int64, __int64);
int OvSubtractOverflowed(void *, __int64, __int64);
int OvMultiplyOverflowed(void *, __int64, __int64);

int LoptFindCandidates(tagLOOP *, int);
Tuple *LoptGetCandidate();
void *LoptGetSubsumeInfo(Tuple *, tagLOOP *);
Tuple *LoptFindIncrementAddSub(tagSYM *, tagLOOP *);
void GoptRehashLexicalHelper(Tuple *, int, int, int);
void Remove(Tuple *);
Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
inline unsigned char UseKind(Tuple *t) { return *(unsigned char *)((char *)t + 0x25); }
inline void SetUseKind(Tuple *t, unsigned char v) { *(unsigned char *)((char *)t + 0x25) = v; }
inline unsigned char DataAt(void *p, unsigned off) { return *((unsigned char *)p + off); }
inline void SetDataAt(void *p, unsigned off, unsigned char v) { *((unsigned char *)p + off) = v; }
__int64 allmul(__int64, __int64);

void ChangeLeafType(Tuple *, TupleType);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvAnd(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);

typedef Tuple *(__fastcall *InsertFn)(Tuple *, Tuple *);
Tuple *MakeBlock();
Tuple *InsertBefore(Tuple *, Tuple *);
Tuple *InsertAfter(Tuple *, Tuple *);
Tuple *LoptGenExpression(Tuple *, void *, int, int);
Tuple *MakeUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *MakeTmpVar(TupleType, void *);
Tuple *MakeIntConst(TupleType, __int64);
void LoptOptimizeLandingPadRange(Tuple *, int, int);
void LoptOptimizeLandingPadPhase1(tagLOOP *, tagFUNC *);
void LoptOptimizeLandingPadPhase2(tagLOOP *, tagFUNC *);
void LoptAddCandidate(Tuple *);
void Unlink(Tuple *);
tagGOPTLIST *GoptListPush(tagGOPTLIST *, void *);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *, void *);
Tuple *FindNextInstr(Tuple *);
Tuple *FindUse(Tuple *, Tuple *);
void UseLeaf(Tuple *);
void HshAddToKillList(tagSYM *, Tuple *);

Tuple *LoptCalcBinary(unsigned long, Tuple *, Tuple *, int);
Tuple *LoptGetCommonBase(Tuple *, Tuple *, Tuple *, Tuple *, int);
void LoptReplaceInductionVariable(tagLOOP *, Tuple *, Tuple *, Tuple *, void *);
void LoptAddScratch(Tuple *);
Tuple *Copy(Tuple *, int);

void LoptCalcClear();
void SduReplicatePureTree(Tuple *, void *, void *);
void ReplaceDst(Tuple *, Tuple *);
void OptInstrExpr(Tuple *);
void LoptLFTRCmp(tagLOOP *, tagFUNC *, Tuple *);
unsigned long LoptTranslateOpcode(unsigned long);
Tuple *MakeHshSym(unsigned long, TupleType, Tuple *, void *, void *);

int InDPStubProcessing();
int DPLoopHasBarriers(tagLOOP *);
void LoptInit(tagLOOP *);
void LoptFindNonInductionVariables(tagLOOP *);
int LoptFindInductionVariables(tagLOOP *);
void LoptCalcDefUse(tagLOOP *);
void LoptCheckEquivClassVars(tagLOOP *);
int LoptCalcLoopCount(tagLOOP *, tagFUNC *);
int LoptCombineInductionVariables(tagLOOP *);
int LoptScalarReplace(tagLOOP *);
void LoptStrengthReduce(tagLOOP *, tagFUNC *, int);
void LoptSaveInitInfo(tagLOOP *);
void LoptEliminateInductionVariables(tagLOOP *, tagFUNC *);
void LoptBlockMoveInit(tagLOOP *);
void LoptLinearFunctionTestReplace(tagLOOP *, tagFUNC *);
void LoptBuildAddressModes(tagLOOP *);
void LoptCountedLoop(tagLOOP *, tagFUNC *);
void LoptHoistFinalValues(tagLOOP *, tagFUNC *);
void LoptSaveSubsumeInductionVariableInfo(tagLOOP *);
void LoptSubsumeInductionVariables(tagLOOP *, tagFUNC *);
int LoptRemoveEmptyLoop(tagLOOP *, tagFUNC *);
void LoptCleanUpLoop(tagLOOP *);
void LoptTerm(tagLOOP *);
void LoptOptimizeBlocks(tagLOOP *, tagFUNC *, int);
tagBLOCK *LoptGetLastBlock(tagLOOP *);
void LoptNestedInit(Tuple *, int);
int LoptAddToArrayIfNotThere(void *, unsigned *, int, Tuple *);
