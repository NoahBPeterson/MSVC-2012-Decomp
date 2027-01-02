// A list of tuples.
#pragma once

class Tuple;

struct tagTUPLIST {
    tagTUPLIST *next;                      // 0x0
    Tuple *tuple;                          // 0x4
};
