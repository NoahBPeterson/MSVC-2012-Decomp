// Profile-guided optimisation state and the compiler structures it looks at (pogo.obj).
#pragma once
#include "fesymbol.h"

struct tagSYMBOL;
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagARC;
struct tagMOD;
struct tagCALLGRAPHNODE;
struct tagPROBEINFO;
class Tuple;

// The compiler's globals are wrapped so that writes to them are checked.  The wrapper is a class so that its mangled
// name, which the object file uses, is the one in the public symbol table.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value_;
public:
    operator T() const { return value_; }
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineSpeedSizeRatio;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

enum POGOCALLPROBETYPES { POGO_CALL_PROBE_ENTRY };
enum POGOARCPROBE_ENUM { POGO_ARC_PROBE_NONE };


int __fastcall MscNumFormalParameters(tagSYMBOL *sym);
int __fastcall PogoAlwaysInline(tagSYMBOL *sym);

int __fastcall PogoAllowZeroTripTest(Tuple *);
void __fastcall PogoAnnotateBranches(tagFUNC *);
void __fastcall PogoAnnotateCatchRet(Tuple *);
void __fastcall PogoAnnotateValueBranch(Tuple *, __int64, __int64);
tagPROBEINFO *__fastcall PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int);
void __fastcall PogoBindCallProbe(tagBLOCK *, Tuple *);
int __fastcall PogoCallNeedsProbes(Tuple *);
int __fastcall PogoCanBindProbesInLoops(tagLOOP *, tagFUNC *);
void __fastcall PogoCheckBranches(tagFUNC *);
void __fastcall PogoDuplicateBranch(Tuple *, Tuple *, int);
void __fastcall PogoDuplicateCallIntrin(Tuple *, Tuple *, int);
void __fastcall PogoFixOPEXITGOTOs(tagFUNC *);
void __fastcall PogoGenEntry(tagFUNC *, Tuple *);
void __fastcall PogoGenerateThunk(tagFUNC *);
void __fastcall PogoHandleLateIntrinsicBranch(Tuple *, int);
void __fastcall PogoHandleTrivialCycle(tagARC *, POGOARCPROBE_ENUM *);
int __fastcall PogoInsertCallProbe(Tuple *, Tuple *, POGOCALLPROBETYPES);
void __fastcall PogoLowerProbes(tagFUNC *);
void __fastcall PogoMarkHotColdLabels(tagFUNC *);
void __fastcall PogoModuleInit(tagMOD *, unsigned short *);
void __fastcall PogoOverridePragStat(tagSYMBOL *);
void __fastcall PogoPlacePathProbes(tagFUNC *);
void __fastcall PogoPlaceScaleProbes(Tuple *, Tuple *);
int __fastcall PogoPreProbeZeroTripTest(tagBLOCK *);
void __fastcall PogoProbeBranches(tagFUNC *);
void __fastcall PogoProbeCall(tagBLOCK *, Tuple *);
void __fastcall PogoProbeEntry(tagFUNC *);
void __fastcall PogoProbeExcept(tagFUNC *, tagBLOCK *, Tuple *);
Tuple *__fastcall PogoProbeIntrinsicFuncPre(Tuple *, tagPROBEINFO **);
void __fastcall PogoQuickSortArcs(tagARC ***, unsigned **, long, long);
void __fastcall PogoQuickSortArcsRec(long, long);
int __fastcall PogoReadSimpleProbes();
void __fastcall PogoRemoveProbes(tagFUNC *);
int __fastcall PogoShouldSpeculativeInline(tagCALLGRAPHNODE *, __int64, tagSYMBOL *);
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);
int __fastcall PogoTupNeedsSimpleProbe(Tuple *);
void __fastcall PogoTupRemoveBranch(Tuple *);
void __fastcall PogoTupRemoveCall(Tuple *);
void __fastcall PogoWriteFunctionInfo(tagFUNC *, long, int);
