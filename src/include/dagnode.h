// The dependence graph: one node for each instruction, one edge for each thing that one has to wait for.
#pragma once

class Tuple;
struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *nextSucc;                  // 0x0: in the list of from
    tagDAGEDGE *nextPred;                  // 0x4: in the list of to
    tagDAGNODE *from;                      // 0x8
    tagDAGNODE *to;                        // 0xc: waits for from
    unsigned mode;                         // 0x10
    unsigned short latency;                // 0x14
    unsigned char flags;                   // 0x16
};

struct tagDAGNODE {
    tagDAGNODE *next;                      // 0x0: in the graph
    tagDAGNODE *prev;                      // 0x4
    tagDAGEDGE *predecessors;              // 0x8: to what this one waits for
    tagDAGEDGE *successors;                // 0xc: to what waits for this one
    tagDAGNODE *nextReady;                 // 0x10
    union {                                // 0x14
        tagDAGNODE *prevReady;
        struct { unsigned short field_14, field_16; };
    };
    int field_18;                          // 0x18
    Tuple *atom;                           // 0x1c
    int field_20;                          // 0x20
    unsigned short predCount;              // 0x24: what it still waits for
    unsigned short succCount;              // 0x26
    unsigned short breakablePreds;         // 0x28: those of predCount that can be broken
    unsigned short field_2a;               // 0x2a
    int heuristic;                         // 0x2c
    unsigned priority;                     // 0x30
    unsigned position;                     // 0x34
    unsigned short field_38;               // 0x38
    unsigned short id;                     // 0x3a
    unsigned char latency;                 // 0x3c
    unsigned char field_3d;                // 0x3d
    unsigned short unit;                   // 0x3e
    unsigned char flags;                   // 0x40
};
