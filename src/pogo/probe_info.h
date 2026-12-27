// The probe information of a tuple (Tuple::field_28) and the compiler structures the probe code reads, for the pogo.obj
// functions in probe_info.cpp and probe_place.cpp. Offsets are read off the code of 17.00.61030.
#pragma once
#include "accessors.h"
#include "context.h"

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagREGION;
struct tagBV;
enum tagMEMPOOL;
struct tagLOOP;
struct tagPOGOCALLSITE;
struct tagPOGOBRANCHINFO;

// Tuple kinds and opcodes the probe code tests.
enum {
    KIND_CALL = 0x0e,
    KIND_BRANCH = 0x11,
    KIND_INTRINSIC = 0x12,
    KIND_VALUEOP = 0x13,
    KIND_PRAGMA = 0x14,
    KIND_SWITCH = 0x17,
    KIND_BLOCK = 0x19,          // start of a basic block
    KIND_LABEL = 0x1a,
    KIND_CODEADDR = 0x1d
};
enum { TUPLE_IS_INSTR = 1 };    // in Tuple::flags
enum {
    OP_CATCHRET = 0x548,
    OP_BRANCH = 0x54d,          // an unconditional jump
    OP_EXITGOTO = 0x54e,
    OP_PROBE = 0x58f            // a KIND_PRAGMA tuple that stands for a probe
};

// The members of Tuple that the probe code uses.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x4
    int opcode;                                         // 0x8
    unsigned char kind;                                 // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };             // 0x18
    union { tagBLOCK *block; tagREGION *region; };      // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    int field_28;                                       // a tagPROBEINFO, or the tagBLOCK of a KIND_BLOCK tuple
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinsic;                           // 0x48  the number of a KIND_INTRINSIC tuple

    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static Tuple *FindNextLabelOrInstrBB(Tuple *t);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindPrevOpcode(Tuple *t, unsigned long opcode);
    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static int HasBranchLabel(Tuple *t);
    static tagREGION *GetRegion(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *Copy(Tuple *t, enum tagMEMPOOL pool);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *args, Tuple *callee, unsigned char,
                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeCodeAddr(unsigned long op, tagSYMBOL *sym);
    static Tuple *MakeEntry(tagFUNC *func);
    static Tuple *MakeExit(tagFUNC *func);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakePragma(unsigned long opcode);
    static Tuple *MakeProbeWithInfo(struct tagPROBEINFO *info);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static void Remove(Tuple *t, int how);
    static void RemoveLabel(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    void set_region(tagREGION *region);
};

enum _pogo_probe_type {
    PROBE_CALL = 0,
    PROBE_CALL_AFTER = 1,
    PROBE_ENTRY = 2,
    PROBE_EXCEPT_ENTRY = 3,
    PROBE_EXCEPT = 4,
    PROBE_MULTI = 5,
    PROBE_INTRINSIC_END = 7,    // after the code an intrinsic was expanded to
    PROBE_INDIRECT_CALL = 8,    // records where a call goes
    PROBE_PATH = 0xb,
    PROBE_COUNT = 0xc,
    PROBE_ASSIGNED = 0xd,       // its counter is also bumped by the assignments of a loop branch
    PROBE_ASSIGNED_AFTER = 0xe,
    PROBE_SCALE_BEGIN = 0xf,
    PROBE_SCALE_END = 0x10,
    PROBE_INFO_11 = 0x11,
    PROBE_INFO_CALL = 0x12,     // the information of a call or intrinsic
    PROBE_INFO_BRANCH = 0x13,   // of a branch
    PROBE_INFO_VALUE = 0x14,    // of an operation whose value is profiled
    PROBE_INFO_VALUEOP = 0x15
};
enum POGOBRANCHTYPE { PBT_LAST_REAL = 2, PBT_INTRINSIC = 3, PBT_VALUE = 4 };
enum POGOBRANCHSTATUS { PBS_NONE = 0, PBS_INVERTED = 1, PBS_ALWAYS = 2, PBS_NEVER = 3, PBS_REMOVED = 4 };
enum POGOCALLPROBETYPES { PCP_BEFORE = 0, PCP_AFTER = 1 };
enum POGOARCPROBE_ENUM {                                // what an arc needs; more than PAP_COUNTED: a counter
    PAP_IGNORED = -1,
    PAP_NONE = 0,               // in the spanning tree: its count follows from the others
    PAP_COUNTED = 1,
    PAP_BRANCH = 2,
    PAP_TREE = 3,               // more than this: may still join the tree
    PAP_USUAL = 4,
    PAP_UNLIKELY = 5            // joins the tree last
};

struct tagPROBEINFO;

// One use of a multi-probe: the list starts in the assignment record's field_18.
struct ProbeUse {
    ProbeUse *next;
    int field_4[5];
    Tuple *probe;                                       // 0x18
};
struct ProbeAssignment {
    int field_0[6];
    ProbeUse *uses;                                     // 0x18
};

struct BranchProbe {
    POGOBRANCHTYPE type;                                // 0x10
    unsigned char site;                                 // 0x14  added twice to the id for the counter number
    unsigned char condition;                            // 0x15  the condition code the branch had
    unsigned short takenKnown : 1;                      // 0x16  no counter is needed on that arc
    unsigned short notTakenKnown : 1;
    unsigned short takenUnlikely : 1;                   //       a counter costs least there
    unsigned short notTakenUnlikely : 1;
    unsigned short hasCounts : 1;
    unsigned short wasSplit : 1;
    unsigned short bits_6 : 1;
    unsigned short isLoopBranch : 1;
    unsigned short bits_8 : 1;
    unsigned short takenProbed : 1;                     //       the arc has its counter already
    unsigned short notTakenProbed : 1;
    unsigned short bits_11 : 5;
    int field_18[2];
    __int64 taken;                                      // 0x20
    union { __int64 notTaken; Tuple *probe; };          // 0x28  while instrumenting: the probe of the branch
    __int64 ratio;                                      // 0x30  taken / (taken + notTaken), in 1/100000000
};
struct CallProbe {
    unsigned callSiteId;                                // 0x10  the call's number in the call graph
    int field_14;
    int field_18;
    Tuple *end;                                         // 0x1c  the marker after an intrinsic's expansion
    Tuple *loopBranch;                                  // 0x20
    int field_24;
    union {
        __int64 count;                                  // 0x28
        struct { Tuple *before; Tuple *after; } counters;
    };
    int field_30[6];
    unsigned char site;                                 // 0x48
    unsigned char flag_1 : 1;                           // 0x49
    unsigned char flag_2 : 1;
    unsigned char flag_4 : 1;
    unsigned char hasPathProbe : 1;
    unsigned char flag_10 : 1;
    unsigned char noProbes : 1;
    unsigned char flag_40 : 2;
    unsigned char flag_100 : 1;                         // 0x4a
    unsigned char isLocalUnwind : 1;
};
struct ValueProbe {
    int *values;                                        // 0x10
    int *counts;                                        // 0x14
    int *field_18;
    __int64 *field_1c;
    int field_20;
    int field_24[3];
    __int64 total;                                      // 0x30
};
struct PlacedProbe {
    int field_10[2];
    union {
        int flags;                                      // 0x18
        ProbeAssignment *assignment;                    //       of a PROBE_MULTI
        __int64 count;                                  //       of a PROBE_COUNT
        struct {
            int field_18;
            union {
                int isEntry;                            // 0x1c  of a PROBE_PATH
                Tuple *branch;                          //       the branch whose late copies the probe serves
            };
            int field_20;
            union {
                int functionId;                         // 0x24
                unsigned short number;                  //       of a PROBE_ASSIGNED
            };
        } path;
    };
};

struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;                          // 0x0
    int kind;                                           // 0x4   _pogo_probe_type
    unsigned id;                                        // 0x8
    int field_c;
    union {
        BranchProbe branch;
        CallProbe call;
        ValueProbe value;
        PlacedProbe placed;
    };
};

struct BottomUpInformation {
    bool __thiscall get_ipIsNoReturn();
    tagBV *__thiscall get_ipKillDerefParamsBv();
    bool __thiscall get_ipNoGlobalStateMods();
    bool __thiscall get_ipNoGlobalStateRefs();
    tagBV *__thiscall get_ipRefDerefParamsBv();
    bool __thiscall get_ipPogoWillReturn();
};
#pragma pack(push, 1)
struct CallGraphNodeData {
    int field_0;
    tagSYMBOL *symbol;                                  // 0x4
    tagSYMBOL *field_8;                                 // 0x8
    char field_c[0x50 - 0xc];
    BottomUpInformation bui;                            // 0x50
    char field_51[0xcb - 0x51];
    int pogoFunctionId;                                 // 0xcb
    int instrCount;                                     // 0xcf
    unsigned field_d3;                                  // 0xd3  instructions that inlining it does not add
    char field_d7[0xe7 - 0xd7];
    unsigned short flavor;                              // 0xe7  what kind of probes it gets
    char field_e9[0xfc - 0xe9];
    unsigned bits_0 : 4;                                // 0xfc
    unsigned bit_4 : 1;
    unsigned bit_5 : 1;
    unsigned bits_6 : 5;
    unsigned bit_11 : 1;
    unsigned bit_12 : 1;
    unsigned bits_13 : 19;
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    char field_8[0x20 - 8];
    unsigned char field_20;                             // 0x20
    char field_21[0x34 - 0x21];
    unsigned char field_34;                             // 0x34
    char field_35[0x37 - 0x35];
    union {
        Tuple *label;                                   // 0x37  the label tuple of a label symbol
        struct {
            int field_37;
            unsigned field_3b;                          // 0x3b
        };
    };
    char field_3f[0x47 - 0x3f];
    unsigned short labelFlags;                          // 0x47  of a label symbol
    char field_49[0x58 - 0x49];
    CallGraphNodeData *node;                            // 0x58
    unsigned field_5c;                                  // 0x5c
    char field_60[0xaa - 0x60];
    tagSYMBOL *thunkTarget;                             // 0xaa
    unsigned flags;                                     // 0xae
};
#pragma pack(pop)

struct tagARC {
    tagARC *nextSucc;                                   // 0x0   in the source's list
    tagARC *nextPred;                                   // 0x4   in the sink's list
    tagBLOCK *source;                                   // 0x8
    tagBLOCK *sink;                                     // 0xc
    int field_10[2];
    __int64 count;                                      // 0x18
    unsigned char counted;                              // 0x20
    int index;                                          // 0x24
};
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x0
    tagBLOCK *prev;                                     // 0x4
    tagARC *preds;                                      // 0x8
    tagARC *succs;                                      // 0xc
    int field_10[2];
    unsigned flags;                                     // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    int field_24[0x1e];
    int field_9c;                                       // 0x9c
    int field_a0[2];
    tagBV *dominators;                                  // 0xa8
    tagLOOP *loop;                                      // 0xac
    int field_b0[2];
    int dfoNumber;                                      // 0xb8
    unsigned char field_bc;                             // 0xbc
    int field_c0[4];
    __int64 count;                                      // 0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                                    // 0x0
    tagBLOCK *last;                                     // 0x4
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x0
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x8
    tagLOOP *loops;                                     // 0xc
    int field_10[0xe];
    unsigned firstLine;                                 // 0x48
    int field_4c[0x26];
    unsigned flags;                                     // 0xe4
};
struct LoopExit {
    int field_0;
    LoopExit *next;                                     // 0x4
};
struct tagLOOP {
    tagLOOP *next;                                      // 0x0
    tagLOOP *inner;                                     // 0x4
    tagLOOP *parent;                                    // 0x8
    int field_c[2];
    tagBLOCK *header;                                   // 0x14
    tagBLOCK *latch;                                    // 0x18
    int field_1c[2];
    struct LoopExit *exits;                             // 0x24
};

// The profile data of the function being compiled.
struct tagPGDSIMPLECOUNTRECORD { __int64 count; };
struct tagPOGOCALLSITE {
    int field_0[7];
    __int64 *counts;                                    // 0x1c
    int *checksums;                                     // 0x20
    unsigned short idCount;                             // 0x24
    unsigned short field_26[5];
    unsigned short countCount;                          // 0x30
    unsigned short field_32;
};
struct tagPOGOBRANCHINFO {
    int field_0[3];
    POGOBRANCHSTATUS status;                            // 0xc
    int field_10;
    int hasLoopProbe;                                   // 0x14
};
struct tagPGDBRANCHRECORD {
    unsigned short id;
    unsigned short type : 4;
    unsigned short site : 4;
    unsigned short status : 4;
    unsigned short flag : 1;
};
struct tagPGDSIMPLEPROBERECORD {
    unsigned short field_0;
    unsigned short id;                                  // 0x2
    int checksum;                                       // 0x4
};
struct PGDFunctionHeader {
    unsigned short field_0[5];
    unsigned short countCount;                          // 0xa
};

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineSpeedSizeRatio;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

static __forceinline tagPROBEINFO *&ProbeOf(Tuple *t) { return *(tagPROBEINFO **)&t->field_28; }

// A branch that depends on something: not the plain jump, and not one of the branch opcodes without a condition.
static __forceinline int IsUnconditionalOp(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline int IsRealBranch(Tuple *t)
{
    unsigned op;
    return t->field_3c || (op = t->opcode) == OP_BRANCH || (op > 0x5bb && !IsUnconditionalOp(op));
}
static __forceinline int IsProbe(Tuple *t) { return t->kind == KIND_PRAGMA && t->opcode == OP_PROBE; }

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
__declspec(noreturn) void __cdecl fatal(int, ...);
tagSYMBOL *__fastcall newlabel();
unsigned long __fastcall LinVirtualToPhysicalLine(unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
int __fastcall LgCanMakeLandingPad(tagLOOP *, tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
void __fastcall FgFreeExistingGraph(tagFUNC *);
struct tagGRAPH;
void __fastcall GrInitDFOWalk(tagGRAPH *);
void __fastcall FgNumberBlocksDFO(tagFUNC *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int __fastcall MscNumFormalParameters(tagSYMBOL *);

int __cdecl PogoWriteLog(const char *, ...);
int __fastcall PogoAllocIDs(int);
tagPROBEINFO *__fastcall PogoAllocProbeInfoFromPool(_pogo_probe_type, int pool);
void __fastcall PogoAddBranchStatus(tagPOGOCALLSITE *, unsigned id, unsigned site, POGOBRANCHTYPE, POGOBRANCHSTATUS, int);
int __fastcall PogoBranchInverted(Tuple *);
int __fastcall PogoCollectStatistics();
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);
int __fastcall PogoFgCheckZeroTripTestsAndCalls(tagFUNC *, int);
__int64 __fastcall PogoFgDynamicInstrCount(tagFUNC *);
void __fastcall PogoFgGenProbabilities(tagFUNC *);
void __fastcall PogoFixOPEXITGOTOs(tagFUNC *);
int __fastcall PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
int __fastcall PogoGetProfileCount(unsigned, __int64 *);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfo(tagPROBEINFO *);
void __fastcall PogoLowerValueProbes(tagFUNC *);
Tuple *__fastcall PogoMdExceptProbeLoc(Tuple *);
void __fastcall PogoMdLowerPathProbe(tagFUNC *, Tuple *);
void __fastcall PogoProbedTupleMismatch(tagFUNC *);
tagPGDBRANCHRECORD *__fastcall PogoReadBranchData(tagPGDBRANCHRECORD *);
tagPGDSIMPLEPROBERECORD *__fastcall PogoReadSimpleProbe(tagPGDSIMPLEPROBERECORD *, tagPGDSIMPLECOUNTRECORD **);
void __fastcall PogoSetBranchStatusDammit(tagPROBEINFO *, POGOBRANCHSTATUS);
tagPROBEINFO *__fastcall PogoSetCallIntrInfo(Tuple *, unsigned);
void __fastcall PogoSetDontExpandIntrin(tagFUNC *);

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagPROBELABELINFO;
enum POGOARCTYPES { ARC_TAKEN = 0, ARC_FALLTHROUGH = 1 };
enum LG_OPTIONS { LG_NONE = 0 };
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
unsigned __fastcall FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
void __fastcall FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *);
unsigned char __fastcall FgCanRemoveLabel(Tuple *);
void __fastcall FgBuildFlowGraph(tagFUNC *, int);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
Tuple *__fastcall FgMakeGoto(Tuple *target, Tuple *where);
void __fastcall LgBuildLoopGraph(tagFUNC *, LG_OPTIONS);
Tuple *__fastcall PogoMdFallThroughProbeLoc(Tuple *);
void __fastcall PogoPlaceMultiProbeAssignments(tagLOOP *, Tuple *, Tuple *, Tuple *);
void __fastcall PogoSetBranchProb(Tuple *);
tagPROBELABELINFO *__fastcall PogoSetLabelInfo(Tuple *, __int64);

tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgInsertSafeAirlockBlock2(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall RgnSetRegionBlock(tagBLOCK *, tagREGION *);
int __fastcall PogoCallNeedsProbes(Tuple *);
int __fastcall PogoIsLocalUnwind(Tuple *);
int __fastcall PogoNeedPathProfile(tagFUNC *);
int __fastcall PogoIgnoreCallTuple(Tuple *);
int __fastcall PogoMdValueProfileOpcode(Tuple *);
Tuple *__fastcall PogoMdCallProbeLoc(Tuple *call, Tuple *before, POGOCALLPROBETYPES);
__int64 __fastcall PogoIntrinBranchFromCount(Tuple *, Tuple *, __int64);
__int64 __fastcall PogoNonReturnCount(Tuple *, Tuple *);
Tuple *__fastcall FgGetLastTuple(tagBLOCK *);
int __fastcall FgNumberArcs(tagFUNC *);
void __fastcall FgTakenNotTaken(tagBLOCK *, tagARC **taken, tagARC **notTaken);
void __fastcall FgWeightGraph(tagFUNC *, tagARC **, int);
void __fastcall LgBuildLoopGraphMinimal(tagFUNC *, LG_OPTIONS);
int __fastcall LgIsParentLoop(tagLOOP *, tagLOOP *parent);
void __fastcall freemem(tagMEMPOOL);
void __fastcall PogoBindCallProbe(tagBLOCK *, Tuple *);
void __fastcall PogoBindLateBranchProbes(tagFUNC *);
void __fastcall PogoComputeArcProbeTypes(tagFUNC *, POGOARCPROBE_ENUM *);
void __fastcall PogoHandleTrivialCycle(tagARC *, POGOARCPROBE_ENUM *);
void __fastcall PogoProbeArc(tagFUNC *, tagBLOCK *, Tuple *, POGOARCTYPES);
void __fastcall PogoQuickSortArcs(tagARC ***, unsigned **, long, long);
void __fastcall PogoProbeCall(tagBLOCK *, Tuple *);
void __fastcall PogoProbeEntry(tagFUNC *);
void __fastcall PogoPlacePathProbes(tagFUNC *);
void __fastcall PogoProbeBranches(tagFUNC *);
void __fastcall PogoWriteFunctionInfo(tagFUNC *, long entryCounter, int);
void __fastcall PogoProbeExcept(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall PogoProbeIntrinsicLoop(tagBLOCK *, tagBLOCK *, __int64, int);

static __forceinline tagBLOCK *BlockOf(Tuple *t) { return *(tagBLOCK **)&t->field_28; }
// The label a branch goes to.
static __forceinline Tuple *TargetOf(Tuple *branch) { return ((tagSYMBOL *)branch->src->sym)->label; }

// Defined in probe_info.cpp and probe_place.cpp.
void __fastcall PogoEngageProbabilityMode(tagFUNC *, int);
void __fastcall PogoProbeExceptEntry(tagFUNC *, Tuple *);
void __fastcall PogoRemoveLoopBranchReferences(Tuple *);
void __fastcall PogoRemoveProbes(tagFUNC *);
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned id);
