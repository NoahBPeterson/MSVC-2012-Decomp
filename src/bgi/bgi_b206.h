// What the walks over calls, initialisers and unsafe symbols in bgi.obj read. Offsets are read off their code.
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "accessors.h"

struct tagSYM;
struct tagMOD;
struct tagSYMTAB;
enum tagMEMPOOL { POOL_0 };

struct initil {
    int kind;                       // 0x00
    initil *next;                   // 0x04
    unsigned long key;              // 0x08
};

struct tagFUNCBODY { tagBLOCK *first; tagBLOCK *last; };
struct tagSYMLIST { tagSYMLIST *next; tagSYMBOL *sym; };
struct _tag_NSYMLIST { unsigned count; tagSYMLIST *head; tagSYMLIST *tail; unsigned pool; };
struct tagTUPLIST { tagTUPLIST *next; Tuple *tuple; };

CHECKED_READ(def)

// Whether `kind` is one of `kinds` (a mask); by value, so that the mask is not folded into a test.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
