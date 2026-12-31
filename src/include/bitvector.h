#pragma once
// Sets of small numbers: symbols, blocks, definitions. There are two kinds behind one head, and the function that works on a set says
// which kind it expects: Sbv... a list of the parts that are not empty, Fbv... all words in a row.
typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {                             // a part of a sparse set: 64 members
    unsigned long firstBit;                 // 0: the number of the lowest one, a multiple of 64
    union {
        BitWord bits;                       // 4
        struct { unsigned low, high; };     // 4, 8: its halves, for the code that works on one at a time
    };
    tagSBV *next;                           // c: in ascending order
};
#pragma pack(pop)

struct tagBV {
    union {
        tagSBV *head;                       // 0: of a sparse set
        BitWord *words;                     // 0: of a dense one
        tagBV *nextFree;                    // 0: while it waits to be used again
    };
    int pool : 8;                           // 4: the tagMEMPOOL its parts come from
    unsigned bitCount : 24;                 // 5: of a dense set, how many numbers it has room for
};
