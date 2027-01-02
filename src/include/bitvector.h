#include "sbv.h"
#pragma once
// Sets of small numbers: symbols, blocks, definitions. There are two kinds behind one head, and the function that works on a set says
// which kind it expects: Sbv... a list of the parts that are not empty, Fbv... all words in a row.
typedef unsigned __int64 BitWord;

struct tagBV {
    union {
        tagSBV *head;                       // 0: of a sparse set
        BitWord *words;                     // 0: of a dense one
        tagBV *nextFree;                    // 0: while it waits to be used again
    };
    int pool : 8;                           // 4: the tagMEMPOOL its parts come from
    unsigned bitCount : 24;                 // 5: of a dense set, how many numbers it has room for
};
