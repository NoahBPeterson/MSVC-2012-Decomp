// Types and declarations shared by the profile-guided flow-graph lowering code
// (pogofg.obj).  Offsets are those read off the disassembly of c2.dll.
#pragma once

// A probe tuple: the PGO side of an instruction or a block boundary.  The
// layout is that of the compiler's Tuple class.
class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    unsigned bits;                // 0x10
    int field_14;                 // 0x14
    union { Tuple *prev; int field_18; };   // 0x18
    union { void *block; int field_1c; };   // 0x1c
    union { unsigned short line; int field_20; }; // 0x20
    unsigned short field_22;      // 0x22
    int field_24;                 // 0x24
    int field_28;                 // 0x28
    int field_2c;                 // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    int field_38;
    int field_3c;                 // 0x3c
    void *field_40;               // 0x40
    int field_44;
    int field_48;                 // 0x48
    unsigned char field_49;       // 0x49
    unsigned char field_4a;
    int field_4;                  // alias used by the PGO walks
};

struct tagBLOCK {
    tagBLOCK *next;               // 0x00
    tagBLOCK *nextAlt;            // 0x04
    Tuple *tuples;                // 0x08
    Tuple *lastTuple;             // 0x0c
    char pad_10[0x20 - 0x10];
    Tuple *branchTuple;           // 0x20
    char pad_24[0xb8 - 0x24];
    int index;                    // 0xb8
    unsigned char counted;        // 0xbc
    char pad_bd[0xd0 - 0xbd];
    __int64 count;                // 0xd0
};

struct tagFUNC {
    char pad[8];
    tagBLOCK *blocks;             // 0x08
    char pad_c[0x48 - 0xc];
    int field_48;                 // 0x48
    char pad_4c[0xe4 - 0x4c];
    int field_e4;                 // 0xe4
};

struct tagFLOWGRAPH {
    char pad[0x20];
};

// The edge objects returned by GrFindEdge have a byte flag at 0x20.
struct PogoEdge {
    PogoEdge *next;               // 0x00
    char pad_4[0x18 - 4];
    int lo18;                     // 0x18
    int hi1c;                     // 0x1c
    unsigned char flag20;         // 0x20
    char pad_21[0x50 - 0x21];
    void *field_50;               // 0x50
};

struct tagPROBEINFO {
    char pad_0[0x18];
    union { int lo18; int field_18; };  // 0x18
    union { int hi1c; int field_1c; };  // 0x1c
    int field_20;                 // 0x20
    int field_24;                 // 0x24
    union { int lo28; int field_28; };  // 0x28
    int hi2c;                     // 0x2c
    union { int lo30; int field_30; };  // 0x30
    union { int hi34; int field_34; };  // 0x34
    int field_38;                 // 0x38
    int field_3c;                 // 0x3c
    void *field_40;               // 0x40
    int field_44;
    int field_48;                 // 0x48
    unsigned char field_49;       // 0x49
    unsigned char field_4a;       // 0x4a
    union { int field_4; int nextOff; }; // 0x4c - convenience alias
};

// Helpers.
int  __fastcall GrFindEdge(void *a, void *b);
void __fastcall FgTakenNotTaken(...);
int  __fastcall PogoIsCallProbe(...);
void *__fastcall PogoAllocProbeInfoFromPool(...);
void *__fastcall MakeProbeWithInfo(...);
void __fastcall InsertBefore(...);
void __fastcall InsertAfter(...);
void *__fastcall PogoFgI64SplitBlock(...);
void __fastcall FgChangeSource(...);
void *__fastcall FindBlock(...);
void __fastcall FgAddArc(...);
int  __fastcall get_ipIsNoReturn(...);
int  __fastcall PogoGetCallInfoCount(...);
int  __fastcall PogoGetBranchStatus(...);
int  __fastcall PogoBranchStatusIsUncond(...);
void *__fastcall PogoFgGetCountBucket(...);
void __fastcall PogoFgQSortBuckets(...);
__int64 __fastcall alldiv(...);
__int64 __fastcall allmul(...);
void *__fastcall memset(void *, int, unsigned);
void *__fastcall getmem(unsigned, unsigned);
__int64 __fastcall ftol2(...);
void *__fastcall PogoFgGetScaleRegion(...);
void *__fastcall PogoLookupBranchInfo(...);
void *__fastcall PogoLookupBranchInfoFromData(...);
int  __fastcall PogoBranchStatusIsLive(...);
void __fastcall PogoSetBranchInfoCount(...);
int  __fastcall PogoGetProfileCount(...);
void __fastcall PogoSetCallInfoCount(...);
void *__fastcall FgSplitBlock(...);
void __fastcall FgWeightFlowGraph(...);
void __fastcall FgDeleteBlock(...);
void *__fastcall FindPrev(...);
void *__fastcall GoptFindNextCompareInstr(...);
void __fastcall PogoFgPushCountsUp(...);
int  __fastcall FuncHasScopeExitFlow(...);
void __fastcall FgFixScopeGotoFlow(...);
void __fastcall PogoFgPrepFinalFG(...);
void __fastcall PogoFgInconsistencyAbort(...);
int  __fastcall PogoFgBackArcCount(...);
int  __fastcall PogoNonReturnCount(...);
int  __fastcall PogoMdIntrinIsCall(...);
int  __fastcall PogoBranchInverted(...);
int  __fastcall FbvTestBit(...);
void __fastcall PogoSetLabelInfo(...);
void __fastcall PogoSetBranchProb(...);
void *__fastcall PogoSwLookupSwitch(...);
void *__fastcall FgGetLastTuple(...);
int  __fastcall HasBranchLabel(...);
void *__fastcall GetCallFeSym(...);

extern int PogoUsingSweepDataOrPGCSpaceOverflowed;
extern int PogoIncrementalAllowed;
extern int PogoNoMDSThunks;
extern void *PogoProbeFlavorInstInstr[];
extern void *g_10021198[];
extern void (*imp__PogoDbWriteFlowGraphStart)(...);
extern void (*imp__PogoDbWriteFlowGraphNode)(...);
extern void (*imp__PogoDbWriteFlowGraphSwitch)(...);
extern void (*imp__PogoDbWriteFlowGraphSwitchData)(...);
extern void (*imp__PogoDbWriteFlowGraphDummy)(...);
extern void (*imp__PogoDbWriteFlowGraphCond)(...);
extern void (*imp__PogoDbWriteFlowGraphUncond)(...);
extern void (*imp__PogoDbWriteFlowGraphFallThrough)(...);
extern void (*imp__PogoDbWriteFlowGraphReturn)(...);
extern void (*imp__PogoDbWriteFlowGraphCall)(...);
extern void (*imp__PogoDbWriteFlowGraphEnd)(...);
extern int (*imp__PogoDbLookupFunctionRef)(...);
