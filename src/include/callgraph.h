// tagCALLGRAPHNODE: a function in the graph of calls: who calls it, what it calls, and what is known about it.
//
// The struct is packed from 0x8c on. The same bytes can have several names there, for what they mean to a phase: each member has a
// view of its own, in the order of the offsets, which _atNN gives. Members of one type at one place stand on one line. field_ and the
// offset is one whose meaning is not known.
#pragma once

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

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    union { tagCALLGRAPHNODE *next; tagCALLGRAPHEDGE *callees_0; };  // 0x0
    union { tagSYMBOL *symbol, *sym, *function, *sym_04; };  // 0x4
    union { tagSYMBOL *alias, *alias_08; };  // 0x8
    union { tagCALLGRAPHEDGE *callees, *calls, *edges, *list_c, *edges_0c; };  // 0xc
    union { tagCALLGRAPHEDGE *callers, *list_10; };  // 0x10
    union { tagCGCALL *rawCalls; tagCALLGRAPHEDGE *callees_14; };  // 0x14
    union { tagCALLGRAPHNODE *layoutNext, *next_18; };  // 0x18
    int field_1c;                                              // 0x1c
    unsigned scratch;                                          // 0x20
    int field_24;                                              // 0x24
    union { tagCONSTPARAMINFO *constants, *constParams; unsigned id_28; };  // 0x28
    union { tagCONSTGLOBINFO *constGlobals, *entries; };  // 0x2c
    tagMEMREFALIGNPARAMINFO *alignments;                       // 0x30
    tagWPARANGEPARAMINFO *ranges;                              // 0x34
    tagBV *restrictParams;                                     // 0x38
    tagBV *almostRestrictParams;                               // 0x3c
    int field_40;                                              // 0x40
    tagCALLGRAPHEDGE *fromRoot;                                // 0x44
    int field_48;                                              // 0x48
    int field_4c;                                              // 0x4c
    union {  // 0x50
        BottomUpInformation info, bottomUp, summary, bui, ip;
        struct { char _at7c_flags_7c[0x2c]; unsigned flags_7c; };
        struct { char _at80_stackSize[0x30]; union { unsigned stackSize, size_80; }; };
    };
    union {  // 0x8c to the end, by offset
        unsigned field_8c;
        struct { unsigned index : 31; unsigned : 1; };
        struct { char _at90_field_90[0x4]; unsigned field_90; };
        struct { char _at90_mark[0x4]; unsigned mark : 31; unsigned profiled : 1; };
        struct { char _at90_low[0x4]; unsigned low : 31; unsigned down : 1; };
        struct { char _at94_popularity[0x8]; union { unsigned short popularity, field_94; }; };
        struct { char _at96_analysis[0xa]; union { CallGraphInfo *escapes; RestrictInfo *restrictInfo; ExceptionSummary *exceptions; GlobalAccess *globals; }; };
        struct { char _at9a_partial[0xe]; PartialInlineInfo *partial; };
        struct { char _at9e_profile[0x12]; FunctionProfile *profile; };
        struct { char _at96_unaliased[0xa]; tagSSRTREE *unaliased; };
        struct { char _ata2_segment[0x16]; union { tagSYMBOL *segment, *pagedSegment; }; };
        struct { char _ata6_deadCatches[0x1a]; tagBV *deadCatches; };
        struct { char _ataa_wpaAnalysis[0x1e]; int wpaAnalysis; };
        struct { char _atb2_flags_b2[0x26]; union { unsigned char flags_b2, flags_b2_u8, recursion, precisionFlags, field_b2; }; };
        struct { char _atb3_flags_b3[0x27]; union { unsigned char flags_b3, flags_b3_u8, field_b3; }; };
        struct { char _atb3_flags_b3_u[0x27]; unsigned flags_b3_u; };
        struct { char _atb7_flags_b7[0x2b]; union { unsigned flags_b7, flags_b7_u; }; };
        struct { char _atb7_flags_b7_u8[0x2b]; unsigned char flags_b7_u8; };
        struct { char _atbb_inlinees[0x2f]; unsigned inlinees; };
        struct { char _atbb_field_bb[0x2f]; int field_bb; };
        struct { char _atbf_order[0x33]; int order; };
        struct { char _atbf_order_u[0x33]; unsigned order_u; };
        struct { char _atc3_paths[0x37]; unsigned paths; };
        struct { char _atc7_id[0x3b]; union { unsigned id, path, optStart, field_c7; }; };
        struct { char _atc7_pogoFunctionId[0x3b]; int pogoFunctionId; };
        struct { char _atcb_instStart[0x3f]; union { unsigned instStart, field_cb; }; };
        struct { char _atcf_size[0x43]; union { int size, field_cf_int; }; };
        struct { char _atcf_count[0x43]; union { unsigned count, instrCount, instructions, instrCount_cf, id_cf, field_cf; }; };
        struct { char _atd3_params[0x47]; union { unsigned params, numParams_d3, field_d3; }; };
        struct { char _atd3_depth[0x47]; union { int depth, field_d3_int; }; };
        struct { char _atd7_derefParams[0x4b]; union { unsigned derefParams, field_d7; }; };
        struct { char _atdb_liveInstructions[0x4f]; union { unsigned liveInstructions, liveCount; }; };
        struct { char _atdb_liveInst[0x4f]; union { int liveInst, field_db; }; };
        struct { char _atdf_field_df[0x53]; unsigned field_df; };
        struct { char _ate3_id_e3[0x57]; unsigned id_e3; };
        struct { char _ate7_flavor[0x5b]; unsigned short flavor; };
        struct { char _ate9_topCmps[0x5d]; union { unsigned short topCmps, scratchLow; }; };
        struct { char _ateb_numCmps[0x5f]; union { unsigned short numCmps, scratchHigh; }; };
        struct { char _ated_stores[0x61]; unsigned short stores; };
        struct { char _atef_loopWeight[0x63]; union { unsigned char loopWeight, field_ef; }; };
        struct { char _atf0_field_f0[0x64]; unsigned char field_f0; };
        struct { char _atf4_firstSite[0x68]; union { unsigned short firstSite, countF4, first, field_f4; }; };
        struct { char _atf6_endSite[0x6a]; union { unsigned short endSite, countF6, callSites, field_f6; }; };
        struct { char _atf8_sites[0x6c]; union { tagVirtualCalleeMapEntry *sites, *virtualCalls, *entries_f8; }; };
        struct { char _atf8_target[0x6c]; tagSYMBOL *target; };
        struct { char _atfc_flags[0x70]; union { unsigned flags, flags_fc, state, field_fc; }; };
        struct { char _atfc_flags_u8[0x70]; union { unsigned char flags_u8, flags_fc_u8, visitFlags, field_fc_u8; }; };
        struct { char _atfc_field_fc_u16[0x70]; unsigned short field_fc_u16; };
        struct { char _atfd_field_fd[0x71]; unsigned char field_fd; };
        struct { char _atfe_flags_fe[0x72]; union { unsigned char flags_fe, field_fe; }; };
        char tail[0x74];
    };
};
#pragma pack(pop)
