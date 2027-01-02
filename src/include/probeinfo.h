// What the profiler knows of a tuple: which counters belong to it, and after the profile was read, what they counted.
#pragma once

class Tuple;
enum POGOBRANCHTYPE;
struct ProbeAssignment;
struct tagPOGOCALLSITE;
struct tagPROBEINFO;
struct casenode_st;

// Of a branch.
struct BranchProbe {
    POGOBRANCHTYPE type;                   // 0x10
    unsigned char copy;                    // 0x14: which copy of the branch it is; added twice to id for the counter
    unsigned char condition;               // 0x15: the condition code the branch had
    union {                                // 0x16
        unsigned short flags;
        struct {
            unsigned short takenKnown : 1;        // no counter is needed on that arc
            unsigned short notTakenKnown : 1;
            unsigned short takenUnlikely : 1;     // a counter costs least there
            unsigned short notTakenUnlikely : 1;
            unsigned short hasCounts : 1;
            unsigned short wasSplit : 1;
            unsigned short bits_6 : 1;
            unsigned short isLoopBranch : 1;
            unsigned short bits_8 : 1;
            unsigned short takenProbed : 1;       // the arc has its counter already
            unsigned short notTakenProbed : 1;
            unsigned short hasProbe : 1;
            unsigned short bits_12 : 4;
        };
    };
    __int64 field_18;                      // 0x18
    __int64 taken;                         // 0x20
    union {                                // 0x28
        __int64 notTaken;
        Tuple *probe;                      // while the counters are put in: the probe of the branch
    };
    __int64 ratio;                         // 0x30: taken / (taken + notTaken), in 1/100000000
};

// Of a call, or of an intrinsic that becomes a loop.
struct CallProbe {
    unsigned callSiteId;                   // 0x10: the number of the call in its function, from 1
    int valueId;                           // 0x14: of a call through a pointer
    tagPROBEINFO *targets;                 // 0x18: and the values that the pointer had
    Tuple *end;                            // 0x1c: the marker after the code of an intrinsic
    Tuple *loopBranch;                     // 0x20
    int field_24;                          // 0x24
    union {                                // 0x28
        __int64 nonReturn;                 // the calls that did not come back
        struct { Tuple *before; Tuple *after; } counters;
    };
    int field_30[4];
    __int64 count;                         // 0x40
    unsigned char copy;                    // 0x48
    union {                                // 0x49
        unsigned char flags_49;
        struct { unsigned char flag_1 : 1, flag_2 : 1, flag_4 : 1, hasPathProbe : 1; };      // while the counters are put in
        struct {                                                                             // when they are read
            unsigned char filled : 1;             // nonReturn has been worked out
            unsigned char isCall : 1;
            unsigned char forceInline : 1;
            unsigned char isCandidate : 1;
            unsigned char flag_10 : 1;
            unsigned char noProbes : 1;
            unsigned char mayThrow : 1;
            unsigned char field_49_7 : 1;
        };
    };
    union {                                // 0x4a
        unsigned char flags_4a;
        struct { unsigned char flag_100 : 1, isLocalUnwind : 1; };                           // while the counters are put in
        struct {                                                                             // when they are read
            unsigned char field_4a_0 : 1;
            unsigned char madeDirect : 1;         // a virtual call
            unsigned char noCounts : 1;           // inlined without counts of its own
        };
    };
};

// Of an operation whose operand is recorded, or of a switch.
struct ValueProbe {
    unsigned *count;                       // 0x10: for each set of values, how many there are
    __int64 **values;                      // 0x14: the values
    __int64 **counts;                      // 0x18: how often each of them came
    __int64 *totals;                       // 0x1c: how often the operation ran
    unsigned kind;                         // 0x20
    int flags;                             // 0x24
    union {                                // 0x28
        struct {
            unsigned set;                  // which of the two sets of values the chosen one is in
            unsigned index;                // 0x2c: and where
            __int64 ratio;                 // 0x30: its share of the total, in 1/100000000
        };
        struct {
            casenode_st *cases;            // of a switch
            int field_2c;
            __int64 defaultCount;          // 0x30
            __int64 defaultProbability;    // 0x38
        };
    };
};

// Of a probe: a tuple that stands for the code of a counter.
struct PlacedProbe {
    union {                                // 0x10
        unsigned counter;
        Tuple *label;                      // of a region
    };
    int field_14;
    union {                                // 0x18
        int flags;
        ProbeAssignment *assignment;       // of a PROBE_MULTI
        __int64 count;                     // of a PROBE_COUNT
        struct {                           // of two counters, one of which is used
            Tuple *selector;
            Tuple *first;                  // 0x1c
            Tuple *second;                 // 0x20
            unsigned secondId;             // 0x24
            unsigned long secondCounter;   // 0x28
        };
        struct {
            int field_18;
            union {
                int isEntry;               // 0x1c: of a PROBE_PATH
                Tuple *branch;             // the branch whose late copies the probe serves
            };
            int field_20;
            union {
                int functionId;            // 0x24
                unsigned short number;     // of a PROBE_ASSIGNED
            };
        } path;
    };
};

struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;             // 0x0: the inlined call that the tuple came in with
    int kind;                              // 0x4: a _pogo_probe_type
    unsigned id;                           // 0x8: the number of the first counter
    int field_c;
    union {
        BranchProbe branch;
        CallProbe call;
        ValueProbe value;
        PlacedProbe placed;
    };
};
