// src/include/mdmiscw.h as fleet session s046 has it; files written against that version build with this one
// Types and helper declarations shared by mdmiscw.obj (the x86 managed-code lowering).
#pragma once
#include "symbol.h"
#include "tuple.h"

struct tagSYM;
struct tagSYMBOL;
struct tagMOD;
struct tagCORSIG;
struct tagCORSIGBUILDER;
struct tagBV;
struct tagFUNC;
struct tagWVMOVERLAY;
struct tagWVMUNDOINFO;
struct tagCILMETASCOPE;
struct tagCALLGRAPHNODE;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
char *getmem(unsigned pool, unsigned size);         // 0x10128440
void freemem(tagMEMPOOL pool);                      // 0x10065f50
void SbvFree(tagBV *bv);                            // 0x100d6b40
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);  // 0x100d3900
unsigned char SbvAnyCommon(tagBV *a, tagBV *b);     // 0x10053c40
void SbvOr(tagBV *dst, tagBV *src);                 // 0x100d6470
void SbvSetBit(tagBV *bv, unsigned bit);            // 0x10055950
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned bit);
tagBV *BvAllocPbv(int pool);                        // 0x10126710

tagSYM *SymMakeUserVar(tagSYMBOL *sym);             // 0x100a8210
tagSYMBOL *SSGetBESym(tagSYMBOL *sym);              // 0x1005fc70
int to_be_emitted(tagSYMBOL *sym, int secondary);   // 0x1011d450
void WvmAllocLocal(tagSYM *sym);                    // 0x100efa30
struct tagSYMTAB;
tagSYMBOL *newname(unsigned, unsigned, int);
tagCORSIG *ModGetCorSig(tagSYMBOL *sym, int);
TupleType p2type(unsigned, unsigned, unsigned short, unsigned short);
int WvmWriteCEEType(char *buf, TupleType type);
unsigned WvmGetTypeSigHash(tagSYMBOL *sym, char *, int);
unsigned long newkey();
tagSYMBOL *newnametab(tagSYMTAB *tab, unsigned a, unsigned long b, unsigned short c, tagMEMPOOL pool, int d, unsigned long e, unsigned char f);
unsigned long SSSetKey(tagSYMBOL *sym, unsigned long key);
char *pstrdup(const char *str, tagMEMPOOL pool);
Tuple *MakeSym(unsigned long opcode, unsigned long type, tagSYM *sym);
Tuple *WvmMakeUnary(int opcode, TupleType type, Tuple *src);
void WvmFixLocalCorSigsTups(tagFUNC *a, tagFUNC *b, Tuple *t);
tagCORSIG *WvmGetCorsigFromLeafTuple(Tuple *t);
void IMetaEncodeCorsig(tagCORSIGBUILDER *b, tagCORSIG *s);
void WvmCheckForLifeDef(Tuple *x, Tuple *y);
tagSYM **WvmCreateLifetimeSyms(tagFUNC *f);
void WvmIdentifyLifetimes(tagFUNC *f);
void WvmReplaceSyms(tagFUNC *f, tagSYM **syms);
int IMetaIsDirectAncestor(tagCILMETASCOPE *s, unsigned a, unsigned b, unsigned c);
int IMetaIsConstructor(tagCILMETASCOPE *s, unsigned token);
char *IMetaGetName(tagCILMETASCOPE *s, unsigned long token, char **out);
int IMetaHasSecurityCheck(tagCILMETASCOPE *s, unsigned token);
void FgBuildFlowGraph(tagFUNC *f, int);
int FgNumberBlocksHelper(void *g, tagSYMBOL *sym, int);
void FgFindDominatorsGraph(void *g);
void SsaOptimize(tagFUNC *f, int, int, int);
void SsaOptimizeEnd(tagFUNC *f);
void WvmUndoCanonAssigns(tagFUNC *f);
void WvmUndoRemoveDeadPhis(tagFUNC *f);
void WvmRenameLifetimes(tagFUNC *f);
void WvmUndoGetInfo(tagFUNC *f);
void WvmUndoAddrCSEs(tagFUNC *f);
void WvmUndoRecalcs(tagFUNC *f);
void WvmUndoBreakupLEA(Tuple *t);
void MscVolatileCleanup(tagFUNC *f);
tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *unused, Tuple *t);
void WvmUndoAttemptUndo(tagSYM *s, Tuple *t, tagWVMUNDOINFO *u, int);
Tuple *FindUse(Tuple *t, Tuple **out);
void WvmComputeLiveOnDef(tagFUNC *f, tagSYM *s);
int WvmOverlayOneLocal(tagWVMOVERLAY *o, tagSYM *s);
int WvmGetUnsupportedMSIL(tagFUNC *f);
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *f);
tagCORSIG *WvmEncodeOmpArg(unsigned char);
void WvmFixLocalCorSigs(tagFUNC *a, tagFUNC *b);
void WvmCastArgumentToVoidPtr(Tuple *t);

extern int tls_10304a04;                             // __tls_index

// Offsets from the public names and the disassembly of mdmiscw.obj.

// The symbol table's direct-substitution bit field, at tagSYMBOL+0xf3.
struct WvmSubstFlags {
    char field_0[0xf3];
    unsigned char bits;
};

struct tagSYMBOL {
    char field_0[0x58];
    WvmSubstFlags *subst;                            // +0x58
};

struct tagFUNC {
    tagSYMBOL *sym;                                  // +0
    char field_4[4];
    void *field_8;                                   // +8
    char field_c[0x10];
    char field_1c[0x48 - 0x1c];
    unsigned field_48;                               // +0x48
};
