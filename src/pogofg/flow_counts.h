// The flow graph of a function with the counts of its profile, as the passes of pogofg.obj see it.
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "accessors.h"
#include "context.h"

struct tagBLOCK;
struct tagSYMBOL;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
class Tuple;

template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
class ValidateNoWorkerWrite {};

// Tuple::kind
enum { KIND_CALL = 0x0e, KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12, KIND_SWITCH = 0x13, KIND_PRAGMA = 0x14,  };
enum {  TUPLE_FLAG_8 = 8 };          // Tuple::flags
enum { OP_JUMP_IF = 0x54d, OP_PROBE = 0x58f };          // Tuple::opcode
// tagPROBEINFO::kind of the pragmas that stand for a probe or for the ends of a region that is scaled
enum { PROBE_CALL = 4, PROBE_SPLIT = 5, PROBE_REGION_START = 0xf, PROBE_REGION_END = 0x10, PROBE_INTRINSIC = 0x12,
       PROBE_BRANCH = 0x13, PROBE_SWITCH = 0x14, PROBE_SWITCH_VALUES = 0x15, PROBE_FIXED = 0xc };

enum { SWITCH_CASES_ONLY = 4 };                         // the cases are counted, the switch itself is not

struct ProbeCounters {
    char field_0[0x1c];
    __int64 *values;                                    // 0x1c
    unsigned *callProbes;                               // 0x20
    char field_24[0x1c];
};
// What a profile knows about a branch or a switch; a pragma tuple has the first fields only.
struct tagPROBEINFO {
    ProbeCounters *counters;
    int kind;                                           // 0x4
    int id;                                             // 0x8
    int field_c;
    union {
        int merged;                                     // 0x10: 3 for a branch whose counts were put together
        unsigned *valueCount;                           //       of a switch: how many values were counted
    };
    union {
        struct {
            unsigned char copy;                         // 0x14: which copy of the branch it is
            unsigned char field_15;
            unsigned short flags;                       // 0x16
        };
        int callCopy;                                   // 0x14: of a call
    };
    union {
        int field_18;
        __int64 fixedCount;                             // 0x18: of a probe that needs no counter
        struct {
            __int64 **valueCounts;                      // 0x18: how often each of the values came
            __int64 *total;                             // 0x1c: how often a switch ran
        };
    };
    union {
        __int64 taken;                                  // 0x20
        struct {
            int switchKind;                             //       SWITCH_CASES_ONLY or another number
            int switchFlags;                            // 0x24
        };
    };
    __int64 notTaken;                                   // 0x28
    __int64 defaultCount;                               // 0x30: of a switch
    __int64 defaultProbability;                         // 0x38
    __int64 field_40;
    unsigned char field_48;
    unsigned char filled : 1;                           // 0x49: notTaken holds the count of the calls that left
    unsigned char isCall : 1;
    unsigned char field_49_2 : 1;
    unsigned char field_49_3 : 1;
    unsigned char field_49_4 : 1;
    unsigned char simulated : 1;                        // the block is split here for an exception
    unsigned char mayThrow : 1;
    unsigned char field_49_7 : 1;
    unsigned char field_4a;
};

#pragma pack(push, 1)
struct BottomUpInformation { bool get_ipIsNoReturn(); };
struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation summary;                        // 0x50
    char field_51[0xab];
    int flags;                                          // 0xfc
};
#pragma pack(pop)

struct CaseCounts {
    __int64 count;
    __int64 field_8[2];
    __int64 probability;                                // 0x18: in units of 1/100000000
};
struct SwitchCase {
    int field_0;
    SwitchCase *next;                                   // 0x4
    char field_8[0x10];
    Tuple *label;                                       // 0x18
    int field_1c;
    CaseCounts *counts;                                 // 0x20
};


enum { ARC_SEEN = 1, ARC_IGNORED = 0x40 };                            // tagARC::flags
struct tagARC {
    tagARC *nextSucc;
    tagARC *nextPred;                                   // 0x4
    tagBLOCK *from;                                     // 0x8
    tagBLOCK *to;                                       // 0xc
    int flags;                                          // 0x10
    int field_14;
    __int64 count;                                      // 0x18
    unsigned char counted;                              // 0x20
};




// The blocks between two pragmas, whose counts are scaled together.
struct ScaleRegion {
    ScaleRegion *next;
    tagBLOCK *first;                                    // 0x4
    tagBLOCK *last;                                     // 0x8
};

struct ScopeExit {
    ScopeExit *next;
    Tuple *tuple;                                       // 0x4
};
struct Scope {
    Scope *next;
    int kind;                                           // 0x4
    char field_8[0x4c];
    ScopeExit *exits;                                   // 0x54
    Tuple *handler;                                     // 0x58
};

struct Options {
    char field_0[0x394];
    int flags;                                          // 0x394
};

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
int FgIsTakenArc(tagARC *, tagBLOCK *);
int PogoCollectStatistics();
char *getmem(unsigned, unsigned);

static __forceinline tagARC *FindArc(tagBLOCK *from, tagBLOCK *to)
{
    return (tagARC *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
}
static __forceinline void DeleteArc(tagFUNC *func, tagARC *arc)
{
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
}
static __forceinline bool IsProbe(Tuple *t, int kind)
{
    return t->kind == KIND_PRAGMA && t->opcode == OP_PROBE && t->probe->kind == kind;
}
CHECKED_READ(condition_3c)
CHECKED_READ(opcode_u32)
static __forceinline bool IsConditionalOpcode(Tuple *t)
{
    return Read_opcode_u32(t) == OP_JUMP_IF ||
        (t->opcode_u32 > 0x5bb && t->opcode_u32 < 0x71d && t->opcode_u32 != 0x627 && t->opcode_u32 != 0x63f && t->opcode_u32 != 0x6ae &&
         t->opcode_u32 != 0x6af);
}
// A branch that may go two ways: it tests something, or its opcode is a conditional jump.
static __forceinline bool MayFallThrough(Tuple *t) { return Read_condition_3c(t) || IsConditionalOpcode(t); }
static __forceinline bool IsConditional(Tuple *t) { return t->kind == KIND_BRANCH && MayFallThrough(t); }
static __forceinline bool IsJump(Tuple *t) { return t->kind == KIND_BRANCH && !MayFallThrough(t); }
