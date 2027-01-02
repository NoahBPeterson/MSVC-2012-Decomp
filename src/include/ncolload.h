// A load that the register allocator puts in, for a value that is in memory.
#pragma once

class Tuple;

struct tagNCOLLOAD {
    tagNCOLLOAD *next;                     // 0x0
    Tuple *insertAt;                       // 0x4
    Tuple *def;                            // 0x8
    unsigned from;                         // 0xc: for a load on the way between two blocks, their numbers
    unsigned block;                        // 0x10
    unsigned position;                     // 0x14
    unsigned defPosition;                  // 0x18
    unsigned flags;                        // 0x1c
};
