// src/include/bgi.h as fleet session s028 wrote it; its files build with this one
// The buffer-security (/GS) helpers in bgi.obj, 17.00.61030.
// Offsets are read off the code; `field_NN` means a field whose meaning is not known yet.
#include "context.h"
#pragma once
#include "symbol.h"

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagSSSYM;



struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};

// The tagSYM returned by SSGetBESym; its `sym` points at the full tagSYMBOL.

struct tagSYMBOL {
    int field_0;
    tagSYM *field_4;                                // 0x04
    unsigned char kind;                             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMBOL *next;                                // 0x0c
    tagSYMBOL *link;                                // 0x10
    int field_14;
    int field_18;                                   // 0x18
    int field_1c;                                   // 0x1c
    unsigned flags;                                 // 0x20
    int field_24;                                   // 0x24
    int field_28;
    int field_2c;
    int field_30;
    unsigned char field_34;                         // 0x34
    unsigned char field_35;
    unsigned char field_36;
    unsigned char field_37;
    unsigned char field_38;
    unsigned char field_39;
    unsigned char field_3a;
    unsigned char field_3b;                         // 0x3b
    union {
        unsigned field_3c;                          // 0x3c
        struct { unsigned char b3c[3]; unsigned char field_3f; };
    };
    unsigned char field_40;                         // 0x40
    unsigned char field_41;
    unsigned char field_42;
    unsigned char field_43;
    int field_44;
    int field_48;
    int field_4c;
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

struct _tag_NSYMLIST {
    unsigned count;                                 // 0x00
    tagSYMLIST *head;                               // 0x04
    tagSYMLIST *tail;                               // 0x08
    unsigned pool;                                  // 0x0c
};

struct tagBLOCK {
    int field_0[7];
    Tuple *first;                                   // 0x1c
};

struct tagFUNCDATA {
    tagBLOCK *blocks;                               // 0x00
};

struct tagFUNC {
    int field_0;
    int field_4;
    tagFUNCDATA *field_8;                           // 0x08
    int field_c[16];                                // padding to 0x4c
    int field_4c;                                   // 0x4c
};

struct tagSSTarget {
    int field_24;                                   // 0x24
};

struct tagSSSYM {
    int field_0;
    int field_4;
    unsigned char field_8;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMBOL *sym;                                 // 0x0c
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned flags;                                 // 0x20
    int field_24;                                   // 0x24
};

// Globals and functions from other objects that bgi.obj refers to.
extern char *getmem(unsigned pool, unsigned size);
extern long allotemp(long size, long align);
extern tagSYM *SSGetBESym(tagSYMBOL *sym);  // defined locally in files that need ECX preserved
extern void StkSetStackAlignment(tagFUNC *func);
extern void PogoHandleLateIntrinsicBranch(Tuple *t, int kind);
extern int ColorLocal(tagFUNC *func, tagSYMBOL *sym, int a, unsigned __int64 b, Tuple *t);
extern unsigned long MapOpcode(unsigned long op);
extern int IsVolatileAddr(Tuple *t);
extern int HasVaAListName(tagSYM *t);
extern int Contains(_tag_NSYMLIST *list, tagSYMBOL *sym);
extern void InsertSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym);
extern void InsertSymbolTail(_tag_NSYMLIST *list, tagSYMBOL *sym);
extern void InsertGuardAfter(tagSYMBOL *sym, int a);
extern int ShouldInsertGuard(tagSYMBOL *sym);
extern void BreakCallSDSU(Tuple *t);
extern Tuple *BreakIntrinsicSDSU(Tuple *t);
extern void BreakSrcSDSU(Tuple *t);
extern void BreakSDSUList(Tuple *t);
extern unsigned CeilDiv(unsigned a, unsigned b);
extern unsigned NumZeroBits(tagSYMBOL *a, tagSYMBOL *b);
extern int IsBetween(Tuple *a, Tuple *b, Tuple *c);
extern int GlobalIsUnsafeCandidate(tagSYMBOL *sym);

enum PadType { PAD_1 = 1, PAD_2 = 2, PAD_4 = 4 };

extern _tag_NSYMLIST g_103e7954;
extern void *g_103e79a4;

