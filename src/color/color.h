// The old (2005/2008) register allocator, kept in this DLL but unused by the 2012 back end.
// The offsets here are read off the code of 17.00.61030.
#pragma once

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

class TupleType {
public:
    unsigned bits;                                      // 0x00
    int CanEnreg() const;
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
class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    unsigned type;                                      // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    int flags2;                                         // 0x1c
    tagBV *bv;                                          // 0x20
    int field_24;                                       // 0x24
    tagSYM *sym;                                        // 0x28
    void *field_2c;                                     // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeSplit(tagBV *bv);
    static void __fastcall Remove(Tuple *t, int how);
    static unsigned char __fastcall QuerySideEffectDst(Tuple *t);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char a);
};

// A virtual register / symbol of the old allocator.
struct tagSYM {
    tagSYM *next;                                       // 0x00
    Tuple *def;                                         // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
    unsigned short field_a;                             // 0x0a
    union {
        tagINTERF *interf;                              // 0x0c  interference list
        unsigned regno;                                 // 0x0c  physical register number (physregs)
    };
    int start;                                          // 0x10  sort key of the live range
    tagSYM *phys;                                       // 0x14  physical reg, or 0
    tagSYM *nextList;                                   // 0x18
    tagSYM *prevList;                                   // 0x1c
    unsigned globalRegno;                               // 0x20  global register number
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
    tagSYM *symList;                                    // 0x2c
    tagSYM *symListEnd;                                 // 0x30
    tagSYM *classNext;                                  // 0x34
    int field_38;                                       // 0x38
    tagPref *prefs;                                     // 0x3c
    tagBV *bv40;                                        // 0x40
    int benefit;                                        // 0x44
    int order;                                          // 0x48  sort key (second)
    int field_4c;                                       // 0x4c
    int field_50;                                       // 0x50
};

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

extern const unsigned short g_1001b2f0[];
extern const unsigned short g_100277b0[];
extern const int RegClass[];

// Thread-local state of the old allocator.
extern __declspec(thread) tagDEFLIST *tls_ca0c;
extern __declspec(thread) tagCOBLOCKLIST *tls_ca08;
extern __declspec(thread) tagGLOBLIST *tls_ca10;
extern __declspec(thread) tagCOMPONENT *tls_ca14;
extern __declspec(thread) int tls_ca18;
extern __declspec(thread) tagBV *tls_ca1c;
extern __declspec(thread) tagSYM *tls_ca20[0x400];
extern __declspec(thread) tagSYM *tls_da20;
extern __declspec(thread) tagBV *tls_115e0[16];
