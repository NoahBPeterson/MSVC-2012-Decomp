// A function in the graph of calls: who calls it, what it calls, and what is known about it.
#pragma once

#include "bottomup.h"

struct CallGraphInfo;
struct ExceptionSummary;
struct FunctionProfile;
struct GlobalAccess;
struct PartialInlineInfo;
struct RestrictInfo;
struct tagCALLGRAPHEDGE;
struct tagCGCALL;
struct tagCGNSCC;
struct tagCONSTGLOBINFO;
struct tagCONSTPARAMINFO;
struct tagLOGNODE;
struct tagMEMREFALIGNPARAMINFO;
struct tagVirtualCalleeMapEntry;
struct tagWPARANGEPARAMINFO;
struct tagPARAMCMP;
typedef tagPARAMCMP CMPARR[];

// Packed: from 0x96 on the members are not aligned.
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                // 0x0: in the list of all nodes
    tagSYMBOL *symbol;                     // 0x4
    tagSYMBOL *alias;                      // 0x8
    tagCALLGRAPHEDGE *callees;             // 0xc
    tagCALLGRAPHEDGE *callers;             // 0x10
    tagCGCALL *rawCalls;                   // 0x14: the calls as the reader saw them, by symbol
    tagCALLGRAPHNODE *orderNext;           // 0x18: in the order of the calls, later in that of the layout
    tagCALLGRAPHNODE **orderLink;          // 0x1c
    union {                                // 0x20
        unsigned scratch;
        CMPARR *cmps;                      // the inliner: its compares of a parameter with a constant
    };
    tagLOGNODE *logNode;                   // 0x24
    tagCONSTPARAMINFO *constParams;        // 0x28
    tagCONSTGLOBINFO *constGlobals;        // 0x2c
    tagMEMREFALIGNPARAMINFO *alignments;   // 0x30
    tagWPARANGEPARAMINFO *ranges;          // 0x34
    tagBV *restrictParams;                 // 0x38
    tagBV *almostRestrictParams;           // 0x3c
    tagBV *shape;                          // 0x40: of its partial inlinee
    tagCALLGRAPHEDGE *fromRoot;            // 0x44
    tagCALLGRAPHEDGE *virtualCallees;      // 0x48
    tagCGNSCC *scc;                        // 0x4c: the cycle of calls it belongs to
    union {                                // 0x50
        BottomUpInformation bottomUp;
        struct {                           // two of its members, for the places that read them without asking
            char field_50[0x2c];
            unsigned deadParamMap;         // 0x7c
            unsigned stackSize;            // 0x80
        };
    };
    union {                                // 0x8c
        unsigned field_8c;
        struct { unsigned index : 31; unsigned field_8c_31 : 1; };
    };
    union {                                // 0x90
        unsigned field_90;
        struct { unsigned low : 31; unsigned down : 1; };            // while the cycles are looked for
        struct { unsigned mark : 31; unsigned profiled : 1; };
    };
    unsigned short popularity;             // 0x94
    union {                                // 0x96: what an analysis keeps for the function while it runs
        void *analysis;
        CallGraphInfo *escapes;            // ecg: which types and parameters it gives away
        RestrictInfo *restrictInfo;        // ip-restrict
        ExceptionSummary *exceptions;      // ip-except
        GlobalAccess *globals;             // wpabu and wpautl: the globals it touches
        tagSSRTREE *unaliased;
    };
    PartialInlineInfo *partial;            // 0x9a
    FunctionProfile *profile;              // 0x9e
    tagSYMBOL *segment;                    // 0xa2
    tagBV *deadCatches;                    // 0xa6
    int wpaAnalysis;                       // 0xaa
    int field_ae;                          // 0xae
    union {                                // 0xb2
        unsigned char flags_b2;
        struct { unsigned char field_b2_0 : 2, unknownEffects : 1, hasInvariantArgs : 1, unoptimizedCaller : 1, precision : 2; };
    };
    union {                                // 0xb3
        unsigned flags_b3;
        struct { unsigned callsAlloca : 1; unsigned field_b3_1 : 31; };
    };
    unsigned flags_b7;                     // 0xb7
    unsigned inlinees;                     // 0xbb
    int order;                             // 0xbf
    unsigned paths;                        // 0xc3
    unsigned optPath;                      // 0xc7: the first number of its paths in the optimized program
    unsigned instPath;                     // 0xcb: and in the instrumented one
    int size;                              // 0xcf: in instructions
    unsigned callSize;                     // 0xd3: the number of its parameters + 1
    unsigned derefParams;                  // 0xd7
    int liveInstructions;                  // 0xdb
    unsigned field_df;                     // 0xdf
    unsigned number;                       // 0xe3: in the file with the call graph
    unsigned short flavor;                 // 0xe7: of its probes
    union {                                // 0xe9
        struct {
            unsigned short topCmps;        // compares at the top level of cmps
            unsigned short numCmps;        // all of them
        };
        struct { unsigned short scratchLow, scratchHigh; };
    };
    unsigned short stores;                 // 0xed: constant stores through the first parameter
    unsigned char loopWeight;              // 0xef
    unsigned char field_f0;                // 0xf0
    char field_f1[3];
    unsigned short firstSite;              // 0xf4: its virtual calls are sites[firstSite] up to endSite
    unsigned short endSite;                // 0xf6
    union {                                // 0xf8
        tagVirtualCalleeMapEntry *sites;
        tagSYMBOL *target;
    };
    union {                                // 0xfc
        unsigned flags;
        struct { unsigned referenced : 1, field_fc_1 : 1, sccState : 2, field_fc_4 : 4, alwaysPartial : 1, field_fc_9 : 1, field_fc_10 : 1, field_fc_11 : 5, field_fc_16 : 1, field_fc_17 : 15; };
    };
};
#pragma pack(pop)
