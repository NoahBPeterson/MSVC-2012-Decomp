// Structured exception handling (except.obj): the tuples, symbols and records that its larger functions share.
// Offsets are read off the code of process_SEH, SehAddOptConstraints and SehCloneFinally.
#pragma once

class Tuple;
struct tagSEHINFO;
struct tagSYMBOL;
struct tagREGION;
enum tagMEMPOOL;

class TupleType {
public:
    unsigned bits;                      // bits 0..11: the size, 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

typedef void (__fastcall *TupleInsert)(Tuple *, Tuple *);

// A register, a memory location or a try's local, as an operand names it.
#pragma pack(push, 1)
struct tagSYM {
    char pad_0[8];
    unsigned char storage;              // 0x08
    char pad_9;
    unsigned char field_a;              // 0x0a: 0x80 used by a handler
    char pad_b[0xd];
    Tuple *def;                         // 0x18
    char pad_1c[0x1b];
    union { Tuple *label; int labelKey; };   // 0x37
    int level;                          // 0x3b: the try level of a label
};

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

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    unsigned operandFlags;              // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned char reached; };   // 0x24
    int field_28;
    union { tagSYMBOL *symbol; tagSYM *indirectSym; };   // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    tagSEHINFO *info;                   // 0x3c
    int field_40;
    int field_44;
    unsigned short intrinsic;           // 0x48

    static Tuple *CopyUniqueList(Tuple *list, Tuple **tail);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple *dst, TupleInsert insert,
                            Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, TupleInsert insert, Tuple *where);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple *dst, Tuple *size,
                              TupleInsert insert, Tuple *where);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakePragma(unsigned long opcode);
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *MakeLabel(tagSYMBOL *symbol);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *target, Tuple *a, Tuple *b,
                             TupleInsert insert, Tuple *where);
    static void Remove(Tuple *t, int keep);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *first, Tuple *last);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static void ReplaceBranchTarget(Tuple *t, Tuple *label, int keep);
    static Tuple *Volatilize(Tuple *t, int all);
    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *FindNextLabelOrInstrBB(Tuple *t);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static unsigned long FindPrevLineOffset(Tuple *t);
    static tagREGION *GetRegion(Tuple *t);
    void set_region(tagREGION *region);
};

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
