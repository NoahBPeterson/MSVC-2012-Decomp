// The old (2005/2008) register allocator, kept in this DLL but unused by the 2012 back end.
// The offsets here are read off the code of 17.00.61030.
#include "context.h"
#pragma once
#include "symbol.h"

struct tagBV;
struct tagSYM;
struct Tuple;
struct tagBLOCK;
struct tagFUNC;
struct tagLOOP;
struct tagDEFLIST;
struct tagGLOBLIST;
struct tagCOBLOCKLIST;
struct tagCOMPONENT;
struct tagPref;

enum GLOBREGLASS_ENUM {
    GRE_CLASS0 = 0, GRE_CLASS1, GRE_CLASS2, GRE_CLASS3
};
enum tagMEMPOOL {
    MEMPOOL_DEFAULT = 0
};


// An entry of the interference list reached through tagSYM::field_c.
struct tagINTERF {
    unsigned bits;                                      // 0x00
    char pad[0xc];
    tagINTERF *next;                                    // 0x10
    char pad2[0x10];
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
};

// Tuple as the old allocator sees it (offsets differ from the new back end's tuple.h).

// A virtual register / symbol of the old allocator.

struct tagPref {
    tagPref *next;                                      // 0x00
    tagSYM *sym;                                        // 0x04
    int count;                                          // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    int field_4, field_8, field_c;
    int field_10, field_14, field_18, field_1c;
    int field_20, field_24, field_28, field_2c;
    int field_30, field_34, field_38, field_3c;
    tagBV *bv40;                                        // 0x40
    tagBV *bv44;                                        // 0x44
    tagBV *bv48;                                        // 0x48
    int field_4c;
    tagBV *bv50;                                        // 0x50
    tagBV *bv54;                                        // 0x54
};

struct tagBLOCKLIST {
    int field_0;                                        // 0x00
    tagBLOCKLIST *next;                                 // 0x04
    tagBLOCK *block;                                    // 0x08
};

struct tagLoopEdge {
    tagBLOCK *block;                                    // 0x00
    tagLoopEdge *next;                                  // 0x04
};

struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    tagBLOCK *header;                                   // 0x14
    int field_18;
    int field_1c;
    int field_20;
    tagLoopEdge *edges;                                 // 0x24
};

struct tagDEFLIST { tagDEFLIST *next; };
struct tagGLOBLIST { tagGLOBLIST *next; };
struct tagCOBLOCKLIST { tagCOBLOCKLIST *next; int field[4]; };
struct tagCOMPONENT { tagCOMPONENT *next; int field_4; };
struct tagFUNC { int field_0; int field_4; tagBLOCK **blocks; };

// Called functions, by the public names in the DLL's symbol table.
void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
unsigned long __fastcall SbvNext(tagBV *bv);
tagSYM *__fastcall ColGetGlobreg(unsigned long reg);
tagSYM *__fastcall InsertInList(tagSYM *list, tagSYM *sym);
int __fastcall CmdLoadCost(tagSYM *sym);
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *bv);
void __fastcall TryToRecalc(tagSYM *sym);
void __fastcall ColSpill(tagFUNC *func, tagSYM *sym);
void __fastcall CorrectDeadBits(tagFUNC *func, GLOBREGLASS_ENUM cls);
int __fastcall CanEnreg(const tagSYM *sym);
int __fastcall ItfPasDirection(Tuple *a, Tuple *b);
int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned a);
Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg);
Tuple *__fastcall RegFindInDstList(tagSYM *sym, Tuple *list, tagSYM *end);
Tuple *__fastcall RegFindInSrcList(tagSYM *sym, Tuple *list, tagSYM *end);
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int a, int b);
void __fastcall InsertAdditionalSplits(tagFUNC *func, tagBV *a, tagBV *b);

extern const int RegClass[];

