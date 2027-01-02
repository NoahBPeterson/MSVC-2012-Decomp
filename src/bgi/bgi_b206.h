// What the walks over calls, initialisers and unsafe symbols in bgi.obj read. Offsets are read off their code.
#pragma once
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
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    char *name;                     // 0x04
    tagMOD *mod;                    // 0x08
    int field_c[3];
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    unsigned long key;              // 0x28
    int field_2c[2];
    unsigned char storage;          // 0x34
    unsigned char segment;          // 0x35
    unsigned char field_36;         // 0x36
    initil *init;                   // 0x37
    unsigned field_3b_low : 10;     // 0x3b
    unsigned isImport : 1;
    unsigned field_3b_11 : 1;
    unsigned field_3b_high : 20;
};
#pragma pack(pop)

struct tagBLOCK { int field_0[7]; Tuple *first; Tuple *last; };
struct tagFUNCBODY { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { int field_0[2]; tagFUNCBODY *body; char field_c[0x3c]; int firstLine; };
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
