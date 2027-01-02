// An arc of the flow graph: a jump or fall-through from one block to another. Each arc is in two lists, the arcs that
// leave its source and the arcs that enter its destination.
#pragma once

struct tagBLOCK;
struct tagPROBEINFO;

struct tagARC {
    tagARC *nextOut;                       // 0x0: the next arc that leaves `source`
    tagARC *nextIn;                        // 0x4: the next arc that enters `destination`
    tagBLOCK *source;                      // 0x8
    tagBLOCK *destination;                 // 0xc
    union { int field_10; unsigned flags; unsigned char flags_u8; };  // 0x10
    union { int field_14; int probeIndex; };                          // 0x14
    union {                                // 0x18: how often the profile saw it taken
        __int64 count;
        unsigned __int64 count_u;
        struct { unsigned countLo, countHi; };
        tagPROBEINFO *probe;               // while the probes are placed
    };
    unsigned char counted;                 // 0x20: `count` is set
    char field_21[3];
    int number;                            // 0x24
    union {                                // 0x28
        __int64 probability;
        struct { int probabilityLo, probabilityHi; };
    };
    __int64 backFrequency;                 // 0x30
};
