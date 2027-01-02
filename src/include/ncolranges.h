// The register allocator's lists of tuple numbers.
#pragma once

// A range of tuple numbers.
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;            // 0x0
    unsigned start, end;                   // 0x8
};

// A list of tuple numbers.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;               // 0x0
    unsigned position;                     // 0x4
};
