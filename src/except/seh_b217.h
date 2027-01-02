// Structured exception handling (except.obj): the tuples, symbols and records that its larger functions share.
// Offsets are read off the code of process_SEH, SehAddOptConstraints and SehCloneFinally.
#pragma once
#include "symbol.h"

class Tuple;
struct tagSEHINFO;
struct tagSYMBOL;
struct tagREGION;
enum tagMEMPOOL;


typedef void (__fastcall *TupleInsert)(Tuple *, Tuple *);

// A register, a memory location or a try's local, as an operand names it.
#pragma pack(push, 1)

struct tagSYMBOL {
    char pad_0[0x35];
    unsigned char kind;                 // 0x35
    char pad_36;
    Tuple *label;                       // 0x37: the label's tuple
    int level;                          // 0x3b: its try level
    char pad_3f[8];
    unsigned short flags_47;            // 0x47
};
#pragma pack(pop)


// The filters' local labels a try's leaves go to.
struct SehLeave {
    SehLeave *next;
    tagSYMBOL *target;                  // 0x04
};

// One __try.
struct tagSEHINFO {
    tagSEHINFO *next;                   // 0x00
    int handler;                        // 0x04: 1 a filter, 2 a __finally
    int state;                          // 0x08: the opcode of the part being walked
    int level;                          // 0x0c
    int field_10;
    int parent;                         // 0x14: levels of the enclosing try
    int parent2;                        // 0x18
    tagSYMBOL *handlerLabel;            // 0x1c
    int field_20;
    tagSYMBOL *finallyLabel;            // 0x24
    tagSYMBOL *filterLabel;             // 0x28
    int field_2c;
    tagSYMBOL *endLabel;                // 0x30
    tagSYMBOL *exitLabel;               // 0x34
    Tuple *start;                       // 0x38
    void *filters;                      // 0x3c
    unsigned flags;                     // 0x40: 4 in its filter, 8 in its handler
    int field_44;
    int field_48;
    int field_4c;
    unsigned reasons;                   // 0x50
    int field_54;
    Tuple *leaveBranch;                 // 0x58
    Tuple *handlerExit;                 // 0x5c
    Tuple *filterExit;                  // 0x60
    char pad_64[0x10];
    Tuple *finallyStart;                // 0x74
    char pad_78[0x20];
    Tuple *managedHandler;              // 0x98
    Tuple *managedEnd;                  // 0x9c
    int field_a0;
    SehLeave *leaves;                   // 0xa4
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                // 0x08
    char pad_c[0x3c];
    int line;                           // 0x48
};

tagSYMBOL *newlabel();
tagSEHINFO *current_try();
