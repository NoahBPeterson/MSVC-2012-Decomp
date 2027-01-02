// tagCALLGRAPHNODE: a function in the graph of calls: who calls it, what it calls, and what is known about it.
//
// The struct is packed from 0x8c on. The same bytes can have several names there, for what they mean to a phase: each member has a
// view of its own, in the order of the offsets, which _atNN gives. Members of one type at one place stand on one line. field_ and the
// offset is one whose meaning is not known.
#pragma once

#include "callgraphnode.h"
#include "bottomup.h"

class Tuple;
struct tagBV;
struct tagCALLGRAPHEDGE;
struct tagCGCALL;
struct tagCONSTGLOBINFO;
struct tagCONSTPARAMINFO;
struct tagINVCOUNTS;
struct tagLOGNODE;
struct tagMEMREFALIGNPARAMINFO;
struct tagPOGOCOUNTS;
struct tagSSRTREE;
struct tagSYMBOL;
struct tagVirtualCalleeMapEntry;
struct tagWPARANGEPARAMINFO;
struct tagFLOWGRAPH;
struct tagPGDFUNCRECORD;
struct tagPGDSIMPLECOUNTRECORD;
struct tagPOGOCOMP;
struct tagPOGODATASET;
struct ProbeRange;

// What each analysis keeps at +0x96 of a node while it runs. The names are ours; the files of the analysis define them.
struct CallGraphInfo;                               // ecg: which types and parameters a function gives away
struct RestrictInfo;                                // ip-restrict
struct ExceptionSummary;                            // ip-except

// The same place for wpabu and wpautl: the globals that a function touches. (Our name.)
struct GlobalAccess {
    union { tagBV *reads, *before, *referenced; };  // 0x0
    union { tagBV *writes, *after, *modified; };    // 0x4
};

// What is known of a function that may be inlined in part. (Our name.)
struct PartialInlineInfo {
    tagBV *params;                                  // 0x0: the parameters that the partial inlinee tests
    union { int *weights, *counts; };               // 0x4: by parameter
    int cost;                                       // 0x8
    int field_c;                                    // 0xc
    union { __int64 count, calls, field_10; };      // 0x10
    union { __int64 benefit, count_18, field_18; }; // 0x18
};

// The recorded profile of a function (/LTCG:PGO). (Our name.)
struct FunctionProfile {
    union { __int64 weight, count; };               // 0x0
    union { tagPOGODATASET *first, *datasets, *field_8; int hasBody; };  // 0x8
    union { int field_c; tagPOGODATASET *field_c_dataset; };  // 0xc
    union { tagPOGODATASET *current, *data, *ds; }; // 0x10
    union { tagPGDSIMPLECOUNTRECORD *counts; int field_14; };  // 0x14
    union { unsigned symbolCount, calleeCount, num_entries, field_18; int blockCount; };  // 0x18
    union { tagBV *symbolUses, *indirect, *entry_bits, *notInlinable; };  // 0x1c: by symbol, like the next three
    tagBV *inCold;                                  // 0x20
    tagBV *inRegion;                                // 0x24
    tagBV *inTry;                                   // 0x28
    union { int probeCount; unsigned field_2c; };   // 0x2c
    ProbeRange *probes;                             // 0x30
    union { unsigned short simpleCount, simpleProbes, field_34; };  // 0x34
    union { unsigned short valueCount, valueProbes, field_36; };  // 0x36
    union { tagSYMBOL **symbols, **callees, **entries; };  // 0x38
    tagPOGOCOMP *component;                         // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    char field_48[8];                               // 0x48
    union { tagPGDFUNCRECORD *record, *handle; };   // 0x50
    void *lastGraph;                                // 0x54
    union { tagFLOWGRAPH *graph, *fg; };            // 0x58
    union { unsigned size, staticInstructions, field_5c; int liveInstrs, field_5c_int; };  // 0x5c
    union { __int64 dynamicInstructions, dynInst; };  // 0x60
    union { int section, index; unsigned rank, index_u, field_68; };  // 0x68
    union {  // 0x6c
        unsigned short flags;
        struct { unsigned short option1 : 1, option2 : 1, optionA : 1, returnsUDT : 1; };
    };
};

