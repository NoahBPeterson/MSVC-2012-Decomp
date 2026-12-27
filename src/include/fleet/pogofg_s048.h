// src/pogofg/pogofg.h as fleet session s048 wrote it; its files build with this one
// Types shared by the profile-guided flow-graph passes in pogofg.obj.
#pragma once
#include "fleet/tuple_s048.h"

struct tagFUNC;
struct tagBLOCK;
struct tagARC;
struct tagFLOWGRAPH;
struct tagPOGOCOUNTBUCKET;
struct tagPROBEINFO;
struct tagBV;
struct tagSYMBOL;

// The count record a tuple keeps in its field at +0x28. Two 64-bit counts live
// at +0x20 and +0x28; the compiler updates the low and high halves separately.
struct PogoCounts {
    char pad0[0x16];
    unsigned short field_16;                // 0x16
    char pad1[0x20 - 0x18];
    union {
        struct { unsigned countA; unsigned countB; };
        __int64 pairA;
    };                                      // 0x20
    union {
        struct { unsigned countC; unsigned countD; };
        __int64 pairC;
    };                                      // 0x28
    char pad2[0x49 - 0x30];
    unsigned char flags49;                  // 0x49
    char pad3[0x4c - 0x4a];
    unsigned char field4c;                  // 0x4c
};

// The compiler's Tuple with the fields the Pogo passes use. Tuple in tuple.h
// stops at +0x34; these passes also reach a few words beyond it.
struct PogoTuple {
    void *vtable;                           // 0x0
    PogoTuple *next;                        // 0x4
    int opcode;                             // 0x8
    unsigned char kind;                     // 0xc
    unsigned char flags;                    // 0xd
    unsigned char field_e;                  // 0xe
    unsigned char condition;                // 0xf
    void *field_10;                         // 0x10
    int field_14;                           // 0x14
    PogoTuple *prev;                        // 0x18
    tagBLOCK *block;                        // 0x1c
    unsigned short line;                    // 0x20
    unsigned short field_22;                // 0x22
    int field_24;                           // 0x24
    PogoCounts *counts;                     // 0x28
    tagPROBEINFO *probe;                    // 0x2c
    PogoTuple *src;                         // 0x30
    PogoTuple *dst;                         // 0x34
    int field_38;                           // 0x38
    PogoTuple *field_3c;                    // 0x3c
    void *field_40;                         // 0x40
};

struct tagPROBEINFO {
    char pad0[0x35];
    unsigned char kind35;                   // 0x35
    char pad1[0x49 - 0x36];
    unsigned char flags49;                  // 0x49
};

struct tagBLOCK {
    tagBLOCK *next;                         // 0x0
    void *field_4;                          // 0x4
    void *field_8;                          // 0x8
    int count;                              // 0xc
    void *field_10;                         // 0x10
    void *field_14;                         // 0x14
    void *field_18;                         // 0x18
    PogoTuple *first;                       // 0x1c
    PogoTuple *last;                        // 0x20
    void *field_24;                         // 0x24
    void *field_28;                         // 0x28
    void *field_2c;                         // 0x2c
    char pad00[0x9c - 0x30];
    tagBV *bv;                              // 0x9c
    char pad0[0xb8 - 0xa0];
    int scaleRegion;                        // 0xb8
    unsigned char scaleFlag;                // 0xbc
    char pad1[0xd0 - 0xbd];
    unsigned arcLo;                         // 0xd0
    unsigned arcHi;                         // 0xd4
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                        // 0x0
    char pad[0x1c];
    PogoTuple *firstTuple;                  // 0x1c
};

struct tagFUNC {
    tagSYMBOL *sym;                         // 0x0
    void *field_4;                          // 0x4
    tagFLOWGRAPH *graph;                    // 0x8
    char pad0[0xe4 - 0xc];
    int flags;                              // 0xe4
    char pad1[0x100 - 0xe8];
    int checksum;                           // 0x100
};

struct tagARC {
    void *field_0;
    tagARC *next;                           // 0x4
    tagBLOCK *block;                        // 0x8
    void *field_c;
    void *field_10;
    void *field_14;
    unsigned countLo;                       // 0x18
    unsigned countHi;                       // 0x1c
    int field_20;
    void *field_24;
    PogoCounts *counts;                     // 0x28
    void *field_2c;
};

struct tagPOGOCOUNTBUCKET {
    int value;                              // 0x0
    int field_4;                            // 0x4
    void *field_8;                          // 0x8
    tagPOGOCOUNTBUCKET *next;               // 0xc
};

// Access-controlled globals in the compiler.
template<class T, class V> struct AccessControlled { T value; };
struct ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;


// Thread-local state used by these passes.
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10744;
extern __declspec(thread) int tls_1074c;
extern __declspec(thread) int tls_10758;
extern __declspec(thread) int tls_1075c;
extern __declspec(thread) int tls_10760;
extern __declspec(thread) int tls_10768;
extern __declspec(thread) int tls_10770;
extern __declspec(thread) int tls_1076c;
extern __declspec(thread) int tls_10774;
extern __declspec(thread) int tls_10780;
extern __declspec(thread) int tls_107c0;
extern __declspec(thread) int tls_107c4;
extern __declspec(thread) int tls_107c8;
extern __declspec(thread) int tls_107fc;
extern __declspec(thread) int tls_10814;
extern __declspec(thread) int tls_10860;
extern __declspec(thread) int tls_10864;
extern __declspec(thread) void *tls_10868;
extern __declspec(thread) void *tls_10870;
extern __declspec(thread) void *tls_10874;
extern __declspec(thread) void *tls_10878;
extern __declspec(thread) int tls_1087c;
extern __declspec(thread) void *tls_1086c;
extern __declspec(thread) int tls_10880;
extern __declspec(thread) int tls_10884;
extern __declspec(thread) int tls_108ac;
extern __declspec(thread) int tls_dbf4;
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_dc54;
extern __declspec(thread) int tls_dcbc;

// The functions of this object file.
int __fastcall PogoFgTailMergeCondBranch(Tuple *);
void __fastcall PogoFgFixLoopInversion(Tuple *, Tuple *);
void __fastcall PogoFgScaleCounts(tagFUNC *);
long __fastcall PogoFgComputeChecksum(tagFUNC *);
void __fastcall PogoFgDisengageProbabilityMode(tagFUNC *);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);
int __fastcall PogoReadFG(tagFUNC *);
void __fastcall PogoFgSetSegmentLoc(tagFUNC *);
tagBLOCK *__fastcall PogoFgI64SplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall PogoFgConnectScaleBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
int __fastcall PogoFgExpandFlow(tagFUNC *);
int __fastcall PogoFgAllowTRE(Tuple *);
void __fastcall PogoFgSimulateEHFlow(tagFUNC *);
void __fastcall PogoFgPropagateCounts(tagFUNC *);
tagPOGOCOUNTBUCKET *__fastcall PogoFgGetCountBucket(tagPOGOCOUNTBUCKET **, tagPOGOCOUNTBUCKET *, __int64, int *);
void __fastcall PogoFgMergeBlockInternal(tagFUNC *, tagBLOCK *, tagBLOCK *, int);
void __fastcall PogoFgRemoveDummyFlow(tagFUNC *);
void __fastcall PogoFgRemoveRedundantExceptProbes(tagFUNC *);
long __fastcall PogoFgComputeChecksumHelper(long, Tuple *);
void __fastcall PogoFgPrepForAnnotation(tagFUNC *, int);
unsigned __fastcall PogoFgScaleCount(__int64);
__int64 __fastcall PogoFgBackArcCount(tagARC *);
void __fastcall PogoFgCreateZeroCountProbabilities(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);
void __fastcall PogoFgSplitBlock(tagBLOCK *, tagBLOCK *, Tuple *);
void __fastcall PogoFgFixMerge(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
void __fastcall PogoFgInconsistencyAbort(tagFUNC *);
__int64 __fastcall PogoFgDynamicInstrCount(tagFUNC *);
void __fastcall PogoFgInitFlowGraph(tagFUNC *, int);
void __fastcall PogoFgFixJccToJcc(Tuple *, Tuple *, int);
void __fastcall PogoFgScaleCountsPropagation(tagFUNC *);
void __fastcall PogoFgPrepFinalFG(tagFUNC *);
__int64 __fastcall PogoFgAirlockCount(tagARC *, tagBLOCK *);
tagBLOCK *__fastcall PogoFgGetScaleRegion(tagFUNC *, tagBLOCK *, Tuple *, int);
int __fastcall PogoFgRemoveSimulatedSEHFlow(tagFUNC *);
void __fastcall PogoFgHandleTRE(tagBLOCK *, Tuple *, Tuple *);
void __fastcall PogoFgInitIgnoredArcs(tagFUNC *);
void __fastcall PogoFgQSortBuckets(tagPOGOCOUNTBUCKET *, int, int);
void __fastcall PogoFgPushCountsUp(Tuple *, __int64);
void __fastcall PogoFgScaleCountsProbability(tagFUNC *);
int __fastcall PogoFgAnnotationPropagation(tagFUNC *);

// Other objects of c2.dll called from here.
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagBV;
struct tagFUNC2;
enum POGOCALLPROBETYPES { POGOCALLPROBETYPES_ZERO = 0 };

tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int __fastcall FgFixScopeGotoFlow(tagFUNC *);
void __fastcall FgUnFixScopeGotoFlow(tagFUNC *);
void __fastcall FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void __fastcall GrDeleteNode(tagGRAPH *, tagGRAPHNODE *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
int __fastcall FgIsTakenArc(tagARC *, tagBLOCK *);
char *__fastcall getmem(unsigned, unsigned);
int __fastcall FuncHasScopeExitFlow(tagFUNC *);
int __fastcall PogoFgSimulateSEHFlow(tagFUNC *);
void __fastcall PogoFgCheckCountsAux(tagFUNC *, int);
void __fastcall PogoFgThresholdComputation(tagFUNC *);
int __fastcall PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
int __fastcall PogoGetProfileCount(unsigned, __int64 *);
int __fastcall PogoInsertCallProbe(Tuple *, Tuple *, POGOCALLPROBETYPES);
int __cdecl PogoPrint(int, const char *, ...);
int __fastcall PogoCollectStatistics();
void __fastcall PogoExpandValueProbes(tagFUNC *);
void __fastcall PogoRemoveProbes(tagFUNC *);
void __fastcall PogoRemoveIllegalTuples(tagFUNC *);
int __cdecl dbprint(const char *, ...);
void __fastcall BvFreePbv(tagBV *);
void __fastcall PogoFgPropagateCountsRegion(tagFLOWGRAPH *, tagBLOCK *, tagBLOCK *, int);
void __fastcall PogoFgGenCountsRegion(tagBLOCK *, tagBLOCK *, __int64);
void __fastcall PogoFgScaleRegion(tagFUNC *, tagBLOCK *, tagBLOCK *);
int __fastcall PogoFgGatherCounts(tagFUNC *);
int __fastcall PogoTupNeedsSimpleProbe(Tuple *);
int __fastcall PogoTupNeedsValueProbe(Tuple *);
void __fastcall PogoAnnotateBranches(tagFUNC *);
void __fastcall FgThreadDFOAndFreeDeadCode(tagFUNC *);
extern "C" { __declspec(dllimport) int __stdcall PogoDbReadFunctionChecksum(int); }
