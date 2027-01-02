// Short lists of symbols and of operands' alias sets.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct Tuple;

// A list of symbols: the front end's or c2's own, whichever the list's owner keeps.
struct tagSYMLIST {
    tagSYMLIST *next;                      // 0x0
    union {                                // 0x4
        tagSYMBOL *symbol;
        tagSYM *sym;
        Tuple *tuple;
    };
};

// A list of the symbols that a memory operand may mean (ItfGetPas).
struct tagPAS {
    tagPAS *next;                          // 0x0
    tagSYM *sym;                           // 0x4
};
