// What the inline.obj functions of addresses.cpp, calls.cpp, createarg.cpp, instrkills.cpp, misc2.cpp, removebesyms.cpp,
// scopes.cpp, shouldinline_t180.cpp and subq_1008ba80.cpp read of c2's structures.
#pragma once
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagTUPLELIST;
struct tagBLOCKLIST;
class Tuple;

class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

enum {
    KIND_REG = 1, KIND_SYM = 2, KIND_ADDR = 3, KIND_DATA_ADDR = 4, KIND_INDIR = 6, KIND_CONST = 7, KIND_FLOAT = 8,
    KIND_CALL = 0xe, KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12, KIND_LABEL = 0x1a,
};
enum { TUPLE_IS_INSTR = 1 };
enum { SYM_ADDRESS_TAKEN = 2 };                         // tagSYM::flags

struct tagCALLINFO {
    struct tagCALLSITE *site;                           // 0x00
    char field_4[0x12];
    unsigned short flags;                               // 0x16
    char field_18[0x32];
    unsigned char field_4a;
};
struct tagCALLSITE {
    char field_0[0x38];
    unsigned flags;                                     // 0x38
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    union {
        void *block;                                    // 0x1c, of an instruction
        struct {                                        // of a leaf
            unsigned : 7;
            unsigned isBase : 1;                        // 0x80: an address inside a memory reference
            unsigned isVolatile : 1;                    // 0x100
        };
    };
    unsigned short line;                                // 0x20
    unsigned short field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; };          // 0x24
    union { int field_28; tagCALLINFO *call; };         // 0x28
    Tuple *formals;                                     // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    union { int field_3c; struct tagSCOPEREF *scope; struct tagRESTRICT *paths; }; // 0x3c
    int field_40;
    int field_44;
    unsigned short intrinsic;                           // 0x48

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **leaf);
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *FindDef(Tuple *t, Tuple *leaf, Tuple **dst);
    static Tuple *FindDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **dst, int limit);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **list);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeInstr(unsigned long op, TupleType type, void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src, void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *leaf);
    static void RemoveDst(Tuple *t, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static int QueryCallSideEffect(Tuple *t);
    static int HasVolatile(Tuple *t);
    static void SetManagedInfoFromTuple(Tuple *t, Tuple *from);
};

struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08  3: a temporary, 5: a formal
    unsigned char flags;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                       // 0x0c  the symbol that this one is a part of
    tagSYM *next;
    int field_14;
    Tuple *def;                                         // 0x18  the single definition
    int field_1c;
    int number;
    int size;                                           // 0x24
    int offset;                                         // 0x28, in the base symbol
    int field_2c;
    int field_30;
    Tuple *actual;                                      // 0x34  what a formal stands for
    char field_38[0xc];
    int depth;                                          // 0x44
};

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)

// The mask passes through the parameter of a second helper: it is kept as a value (`and`, not `test`), and unlike a named
// local it gets no stack slot.
static __forceinline int Kept(int mask)
{
    __assume((unsigned)mask <= 0xfff);
    return mask;
}
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int KindIn(const Tuple *t, int kinds)
{
    return Kept((1 << Read_kind(t)) & kinds);
}
// The same with a named mask, which does get a stack slot.
static __forceinline int KindIs(const Tuple *t, int kinds)
{
    int mask = (1 << Read_kind(t)) & kinds;
    __assume((unsigned)mask <= 0xfff);
    return mask;
}
static __forceinline int IsReg(const Tuple *t)
{
    return KindIn(t, 6);
}

enum { OP_LDOBJ = 0x524, OP_ASSIGN = 0x50d };
