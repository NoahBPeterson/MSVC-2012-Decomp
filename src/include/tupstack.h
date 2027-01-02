// The tuples that an expression is being made of, in the reader and the lowering passes.
#pragma once

class Tuple;

struct tagTUPSTACK {
    tagTUPSTACK *next;                     // 0x0
    Tuple *head, *tail;                    // 0x4
    union {                                // 0xc
        struct { unsigned short flags, field_e; };
        int flagsAndField_e;               // both, where a new node clears them
    };
    Tuple *list;                           // 0x10
    tagTUPSTACK *prelist, *postlist;       // 0x14
};
