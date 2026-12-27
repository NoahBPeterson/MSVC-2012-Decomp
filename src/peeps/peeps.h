// Declarations shared by the peeps.obj reconstructions.  Nothing here changes a layout in src/include/.
// The helpers are the other back-end entry points; only their public names are known.  The declarations
// below are the ones the reconstructions call with, and are kept local to this directory.
#pragma once
#include "tuple.h"
#include "context.h"

struct tagSYM {
    int field_0;
    int field_4;
    union { int field_8; unsigned char byte_8; };
    union { tagSYM *field_c; unsigned char byte_c; };
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    void *field_38;
    tagSYM *field_3c;
    int field_40;
    int field_44;
};

struct tagBLOCK;
struct tagSYMBOL;
struct tagFUNCInner {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFUNCBlockLists {
    tagBLOCK *field_0;
    Tuple *field_4;
};
struct tagFUNC {
    char pad_0[8];
    tagFUNCBlockLists *field_8;
    char pad_c[0x3c];
    int field_48;
};

struct tagTUPLIST {
    Tuple *field_0;
    Tuple *field_4;
    tagTUPLIST *next;
};

extern int ImageBaseSsr;
extern int FWvmSafe;
extern int g_103fa82c;

// Tuple helpers.  These are public names of c2.dll; the exact declarations are not published, so the
// reconstructions call them with the argument shapes they use.  All are __fastcall.
int  __fastcall MscIsTupCopy(void *t, void *arg);
int  __fastcall PpIsStoreDstSameAsSrc2(void *t);
void *__fastcall Copy(void *t, void *pool);
void *__fastcall ReplaceSrc(void *t, void *a, void *b, void *c);
void *__fastcall ReplaceDst(void *t, void *a, void *b, void *c);
void *__fastcall ReplaceSrcMemOpt(void *t, void *a, void *b, void *c);
void *__fastcall ReplaceDstMemOpt(void *t, void *a, void *b, void *c);
void *__fastcall ReplaceSrcVolatile(void *t, void *a, void *b, void *c, void *d, void *e);
void *__fastcall ReplaceAndUnlinkSrc(void *t, void *a, void *b, void *c);
void *__fastcall ReplaceAndUnlinkDst(void *t, void *a, void *b, void *c);
void *__fastcall RemoveSrc(void *t, void *a);
void *__fastcall AppendSrc(void *t, void *a, void *b);
void  __fastcall Remove(void *t);
void  __fastcall Free(void *t);
void *__fastcall FindSrcSym(void *t, void *sym);
void *__fastcall FindDstSym(void *t, void *sym);
void *__fastcall FindUseSym(void *t, void *sym);
void *__fastcall MakeUnary(unsigned long op, TupleType type, void *a, void *b, void (__fastcall *insert)(Tuple *, Tuple *), void *c);
void *__fastcall FindMemRef(void *t, void *a, void **out);
void *__fastcall FindSrcRegInterf(void *t, void *sym);
void *__fastcall FindDstRegInterf(void *t, void *sym);
void *__fastcall FindDef(void *t, void *leaf, void **out);
int  __fastcall ReadsVolatile(void *t);
void *__fastcall Volatilize(void *t, void *n);
int  __fastcall MapOpcode(unsigned long op);
void *__fastcall RegGetSubReg(void *a, void *b, void *c, void *d);
void *__fastcall LoMakeTmpVarReg(TupleType type);
void *__fastcall SymMakeTmpVar(TupleType type);
void *__fastcall MakeReg(unsigned long reg, TupleType type, void *a, void *b);
void *__fastcall MakeSym(unsigned long op, TupleType type, void *sym);
void *__fastcall MakeEa(unsigned long op, TupleType type, void *sym, __int64 offset, void *a, void *b);
void *__fastcall MakeDataAddr(unsigned long op, void *sym);
void *__fastcall MakeIntConst(TupleType type, __int64 value);
void  __fastcall InsertBefore(void *where, void *t);
void  __fastcall InsertAfter(void *where, void *t);
void *__fastcall SymMakeEquiv(void *sym, TupleType type, __int64 a, void *b);
void *__fastcall SymMakeUserVar(void *sym);
int  __fastcall MscCanReplaceMemWithReg(void *a, void *b, void *sym, void *n);
int  __fastcall ItfPartialInterf(void *a, void *b);
int  __fastcall ItfKilledInRange(void *a, void *b, void *c);
int  __fastcall PpDstUsedInAddr(void *t);
void *__fastcall PpAllocateTuplist(void *out);
int  __fastcall PpIs1ShiftLeft(void *a, void *b, void *c, void *d, void *e, void *f);
void  __fastcall PpRetypeTmpVar(void *t, TupleType type);
unsigned long __fastcall PpZeroExtendPeepGetOpCode(unsigned short t);
void  __fastcall PpNullUseTup(void *t);
int  __fastcall PpCanDeleteDefMov(void *a, void *b);
int  __fastcall PpCanDeleteUseMov(void *a, void *b);
int  __fastcall allshl(void *a, void *b);
void  __fastcall Init(void *a, void *b, void *c, void *d);
unsigned char __fastcall get_kind(void *t);
int  __fastcall CmpLeafs(void *a, void *b);
int  __fastcall EquivType(void *a, void *b);

// The peephole passes in this object file.
int  __fastcall PpAddrFold(Tuple *t);
void __fastcall PpCreateSegOff(Tuple *t);
int  __fastcall PpExpandAddrMov(Tuple *t);
void __fastcall PpCommutativePeep(Tuple *t);
int  __fastcall PpGenBitTest(Tuple *t, Tuple **out);
void *__fastcall PpExtraCompare(void *a, void *b, void *sym, void *c, void *d, void *e);
void __fastcall PpLengthenImmeds(void *t);
void __fastcall PpOptimizeGlobalAddrs(tagFUNC *func);
void __fastcall PpLocalCSE(tagFUNC *func);
void __fastcall PpGatherInfo(tagFUNC *func);
void __fastcall PpBitOp(Tuple *t, unsigned long n);
Tuple *__fastcall PpZeroExtendPeep(Tuple *a);
void __fastcall PpEliminateMoves(void *t);
void __fastcall Peeps(tagFUNC *func);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(void *t, unsigned char cc);
