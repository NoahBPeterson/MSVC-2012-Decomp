// src/include/bgi.h as fleet session s028 wrote it; its files build with this one
// The buffer-security (/GS) helpers in bgi.obj, 17.00.61030.
// Offsets are read off the code; `field_NN` means a field whose meaning is not known yet.
#include "context.h"
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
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


struct tagFUNCDATA {
    tagBLOCK *blocks;                               // 0x00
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

