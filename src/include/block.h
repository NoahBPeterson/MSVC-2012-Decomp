// tagBLOCK: one basic block of a function: the tuples from first to last, with no jump into or out of the middle.
//
// The blocks of a function are a list (next, prev), and the arcs between them are the control flow graph. The bytes from 0x24
// to 0xac belong to whichever phase of the compiler is running, mostly as sets of values (tagBV), so the same bytes have several
// names there. Members of one type at one place stand on one line: they are the same bytes, named for what they mean to a phase.
// field_ and the offset is one whose meaning is not known.
#pragma once

class Tuple;
struct tagARC;
struct tagBV;
struct tagDD_SCC;
struct tagFUNC;
struct tagGOPTLIST;
struct tagHOTZONE;
struct tagLOOP;
struct tagNATURALLOOP;
struct tagREGION;
struct tagTRACE;

struct tagBLOCK {
    tagBLOCK *next;                                            // 0x0
    union { tagBLOCK *prev, *previous; int number_4, kind; unsigned char kind_u8; };  // 0x4
    union { tagARC *incoming, *preds, *pred, *in, *predecessors, *outArcs, *arcs_8; tagBLOCK *inner; };  // 0x8
    union {  // 0xc
        tagARC *outgoing, *succs, *successors, *succ, *arcs, *preds_c, *out, *arc, *inArcs, *edges;
        int succs_int;
        tagBV *outgoing_bv;
        tagBLOCK *first_c, *child;
        struct { char _atc_flags_d[1]; unsigned char flags_d; };
    };
    union { tagBLOCK *nextDFO, *post_next; };  // 0x10
    union { tagBLOCK *dfoNext, *nextDfo, *orderNext; };  // 0x14
    union {  // 0x18
        unsigned flags;
        int flags_int, segment;
        unsigned char flags_u8, lowFlags, flags0;
        struct { unsigned reachedOut : 1; unsigned reachedIn : 1; };
        struct { unsigned inInlinee : 1; };
        struct { unsigned reached : 2; };
    };
    union {  // 0x1c
        Tuple *first, *marker, *firstTuple, *head, *begin, *start, *stop, *tuples, *firstTup;
        tagBLOCK *first_block;
    };
    union { Tuple *last, *end, *lastTuple, *branchTuple, *tail; tagBLOCK *last_block; };  // 0x20
    union {  // 0x24
        int generated, flags_24, gen_24;
        unsigned spIn, liveIn_24, gen_24_u, flags_24_u, used;
        tagBV *liveGen, *uses, *live_24, *used_bv, *field_24;
        tagTRACE *trace;
        tagREGION *entry;
        void *probes;
    };
    union {  // 0x28
        int killed;
        tagBV *liveKill, *defs, *kill_28, *writtenThrough, *field_28;
        unsigned in_28, liveOut_28;
        tagREGION *own;
    };
    union {  // 0x2c
        tagBV *liveIn_2c, *gen, *inlined, *bv, *exposed, *kills_2c, *live_2c, *kill_2c, *defs_2c, *def_bv, *field_2c;
        int liveIn_2c_int, onStack;
        unsigned out_2c, def;
        tagREGION *exit;
    };
    union {  // 0x30
        tagBV *liveOut_30, *use, *gen_30, *upward, *liveIn_30, *used_30, *uses_30, *field_30;
        int liveOut_30_int, discovery;
        unsigned gen_30_u, use_u;
        tagFUNC *func;
        tagDD_SCC *component;
    };
    union { tagBV *kill, *deadGen, *kills, *aliasKill, *liveOut_34, *field_34; unsigned kill_u; };  // 0x34
    union {  // 0x38
        tagBV *deadKill, *reachIn, *in_38, *savedIn, *aliasLive, *field_38;
        int group;
        unsigned in_38_u, liveIn_38;
    };
    union {  // 0x3c
        tagBV *deadIn, *reachOut, *out_3c, *reaching, *savedOut, *field_3c;
        int visited;
        unsigned liveOut_3c, out_3c_u;
        tagBLOCK *workNext;
    };
    union { tagBV *deadOut, *physIn, *addressed, *candidateIn, *numbersIn, *field_40; };  // 0x40
    union { tagBV *physOut, *escaped, *candidateOut, *gen_44, *numbersOut, *liveOut_44, *field_44; };  // 0x44
    union {  // 0x48
        tagBV *liveIn, *live_48, *in_48, *before, *kill_48, *initialIn, *mask, *defined, *field_48;
        unsigned discovery_48;
    };
    union { tagBV *liveOut, *out_4c, *altered, *initialOut, *live_4c, *field_4c; unsigned low; };  // 0x4c
    union { tagBV *live, *ranges, *touched, *hoisted, *expressionsIn, *field_50; };  // 0x50
    union { tagBV *available, *physUsed, *availOut, *physTouched, *expressionsOut, *field_54; };  // 0x54
    union { tagBV *converted, *field_58; };  // 0x58
    union { tagBV *avail, *availIn, *field_5c; unsigned extraUse; };  // 0x5c
    union { tagBV *kill_60, *availOut_60, *field_60; unsigned extraKill; };  // 0x60
    union { tagBV *aliasesIn, *field_64; };  // 0x64
    union { tagBV *aliasesOut, *field_68; };  // 0x68
    tagBV *df;                                                 // 0x6c
    union { int state, nchild; };  // 0x70
    union { tagBLOCK *dominator, *idom; };  // 0x74
    int field_78;                                              // 0x78
    int field_7c;                                              // 0x7c
    int field_80;                                              // 0x80
    union { tagBV *phisThree, *phiCode; };  // 0x84
    union { tagBV *phisOne, *phiAliased; };  // 0x88
    union { tagBV *constPhisOne, *phiAliasedHsh; };  // 0x8c
    union { tagBV *phisTwo, *phiMachOps; };  // 0x90
    int field_94;                                              // 0x94
    int field_98;                                              // 0x98
    union { tagBV *dominators, *dom, *bv_9c, *doms; int number_9c; };  // 0x9c
    union { tagBV *postDominators, *postDom, *dom_a0; };  // 0xa0
    union { tagBV *dominated, *blocks, *field_a4; };  // 0xa4
    union { tagBV *dominators_a8, *reach, *doms_a8, *reaching_a8, *reachingBlocks, *field_a8; int reachInfo; };  // 0xa8
    union {  // 0xac
        tagLOOP *loop, *loops, *owner, *first_loop;
        Tuple *loop_tuple, *loopTuple;
        int loop_int;
        unsigned key;
        tagNATURALLOOP *naturalLoop;
    };
    tagNATURALLOOP *loop_b0;                                   // 0xb0
    tagHOTZONE *zone;                                          // 0xb4
    union { int number, order, id, index_int, weight; unsigned number_u, cluster, index, id_u, bitNumber; };  // 0xb8
    union {  // 0xbc
        unsigned char profiled, scaleFlag, hasCount, counted, visited_bc, hasProfile, countValid;
        struct { char _atbc_depth[2]; union { short depth, loopDepth_s; }; };
        struct { char _atbc_loopDepth[2]; union { unsigned short loopDepth, level; }; };
    };
    short field_c0;                                            // 0xc0
    tagGOPTLIST *copyState;                                    // 0xc4
    union { int copyStateUsers; unsigned phiMark; };  // 0xc8
    int field_cc;                                              // 0xcc
    union {  // 0xd0
        __int64 count, frequency, freq, weight_d0, pogoCount;
        unsigned __int64 count_u64, heuristicMask, nonReturnCount, weight_d0_u64;
        int liveIn_d0, weight_lo, low_d0;
        unsigned countLow, arcLo;
        struct { char _atd0_liveOut_d4[4]; union { int liveOut_d4, high; }; };
        struct { char _atd0_countHigh[4]; unsigned countHigh; };
        struct { char _atd0_arcHi[4]; unsigned arcHi; };
    };
    union { int field_d8; unsigned char pressure; };                                              // 0xd8
    int field_dc;                                              // 0xdc
};
