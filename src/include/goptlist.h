// The global optimizer's lists.
#pragma once

struct tagSYM;
class Tuple;

struct tagGOPTLIST {
    tagGOPTLIST *next;                     // 0x0
    union { Tuple *tuple; tagSYM *sym; void *item; };  // 0x4
};
