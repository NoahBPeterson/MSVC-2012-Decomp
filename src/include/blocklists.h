// Lists of blocks and of regions.
#pragma once

struct tagBLOCK;
struct tagREGION;

struct tagBLOCKLIST {
    tagBLOCK *block;                       // 0x0
    tagBLOCKLIST *next;                    // 0x4
    int weight;                            // 0x8
};

struct tagREGIONLIST {
    tagREGION *region;                     // 0x0
    tagREGIONLIST *next;                   // 0x4
};
