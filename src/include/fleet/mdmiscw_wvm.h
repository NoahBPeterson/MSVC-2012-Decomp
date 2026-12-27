// The types that the managed-code (MSIL) lowering functions of mdmiscw.obj share: Wvm*.cpp in src/mdmiscw/.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBV;
struct tagBLOCK;
struct tagOOHASH;
struct tagCILMETASCOPE;
struct tagCORSIGBUILDER;
struct tagCALLGRAPHNODE;
struct tagSBVNEXTPOS;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// ECMA-335 element types.
enum CorElementType {
    ELEMENT_TYPE_END = 0, ELEMENT_TYPE_VOID = 1, ELEMENT_TYPE_I1 = 4, ELEMENT_TYPE_U1 = 5, ELEMENT_TYPE_I2 = 6,
    ELEMENT_TYPE_U2 = 7, ELEMENT_TYPE_I4 = 8, ELEMENT_TYPE_U4 = 9, ELEMENT_TYPE_I8 = 0xa, ELEMENT_TYPE_U8 = 0xb,
    ELEMENT_TYPE_R4 = 0xc, ELEMENT_TYPE_R8 = 0xd, ELEMENT_TYPE_PTR = 0xf, ELEMENT_TYPE_I = 0x18, ELEMENT_TYPE_U = 0x19,
    ELEMENT_TYPE_FNPTR = 0x1b,
};

// A type signature: its length and that many bytes of ECMA-335 element types.
struct tagCORSIG {
    unsigned length;
    char bytes[2];
};

struct TypeSigNode;
struct tagMOD {
    char field_0[0x2f4];
    char metaScope[0x328 - 0x2f4];                   // a tagCILMETASCOPE
    tagOOHASH *classes;                              // +0x328
    char field_32c[0x340 - 0x32c];
    TypeSigNode **typeSigs;                          // +0x340, 64 buckets
    char field_344[0x398 - 0x344];
    unsigned char field_398;
    // The assertion keeps the module pointer apart from the address made of it (`lea`, not `add`).
    __forceinline tagCILMETASCOPE *Scope() { __assume(this != 0); return (tagCILMETASCOPE *)metaScope; }
};

struct tagOONODE {
    char field_0[0x34];
    unsigned field_34_0 : 1;
    unsigned field_34_1 : 2;
    unsigned field_34_3 : 1;
};

struct SymbolScope {
    char field_0[8];
    tagCORSIG *corsig;                               // +8
    char field_c[4];
    unsigned token;                                  // +0x10
    signed char field_14;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                                      // +4
    tagMOD *module;                                  // +8
    char field_c[0x1c - 0xc];
    long size;                                       // +0x1c
    unsigned long flags;                             // +0x20
    char field_24[0x34 - 0x24];
    unsigned char kind;                              // +0x34
    unsigned char field_35;
    unsigned char field_36;
    char field_37[0x3b - 0x37];
    unsigned baseType : 5;                           // +0x3b
    unsigned storage : 4;
    unsigned field_3c_1 : 1;
    unsigned imported : 1;                           // bit 10: get_nonimport gives the symbol behind it
    unsigned field_3c_3 : 6;
    unsigned field_3d_1 : 1;                         // bit 17
    unsigned field_3d_2 : 2;
    unsigned field_3d_4 : 1;                         // bit 20
    unsigned field_3d_5 : 11;
    unsigned char field_3f_0 : 1;                    // +0x3f
    unsigned char symbolClass : 3;
    unsigned char field_3f_4 : 1;
    unsigned char hasNativeCorsig : 1;
    unsigned char field_3f_6 : 2;
    char field_40[0x4d - 0x40];
    unsigned token4d;                                // +0x4d
    char field_51[3];
    union {
        struct { char field_54; tagCORSIG *corsig; };    // +0x55
        SymbolScope *scope;                              // +0x54
    };
    char field_59[3];
    unsigned flags5c;                                // +0x5c
    char field_60[0x6c - 0x60];
    tagCORSIG *nativeCorsig;                         // +0x6c
    char field_70[0x9e - 0x70];
    unsigned token;                                  // +0x9e, of a function
};
#pragma pack(pop)
enum { SYMBOL_HAS_TOKEN = 0x200000, SYMBOL_HAS_CORSIG = 0x2000000 };

class TupleType {
public:
    unsigned bits;                                   // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { TUPLE_IS_INSTR = 1 };
class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e, condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    unsigned operandFlags;                           // +0x1c, the low four bits: the scale of an address
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;                                 // +0x24
        tagSYMBOL *symbol;                           // of kind 4
        unsigned char phiLive;                       // of an SSA phi: something uses its value
    };
    union { tagBLOCK *block; tagSYMBOL **entrySymbol; }; // +0x28, of a block or a function's entry
    union { Tuple *parameters; tagSYM *dataSym; tagSYMBOL *label; };   // +0x2c
    union { Tuple *src; Tuple *base; };              // +0x30, of an address: base and index
    union { Tuple *dst; Tuple *index; };             // +0x34
    int displacement;                                // +0x38
    Tuple **region;                                  // +0x3c
    int field_40, field_44;
    unsigned short intrinsic;                        // +0x48

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static tagSYMBOL *GetFeSym(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Unlink(Tuple *t);
    static void Remove(Tuple *t, int = 0);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *ReplaceDstMemOpt(Tuple *t, Tuple *old, Tuple *replacement);
};

// The operators of the MSIL back end.
enum {
    OP_LEA = 0x114, OP_CAST = 0x510, OP_CONVERT = 0x514, OP_PHI = 0x529, OP_ADD = 0x52c, OP_SUB = 0x52d,
    OP_SHL = 0x52e, OP_MUL = 0x530, OP_OMP_REGION = 0x579,
};
enum { KIND_SYM = 2, KIND_ADDRESS = 5, KIND_INTCONST = 7, KIND_CALL = 0xe, KIND_ENTRY = 0x17, KIND_BLOCK = 0x19 };

struct tagWVMUNDOINFO;
struct SymLifetimes {
    SymLifetimes *next;
    tagBV *defs;
};
struct tagSYM {
    TupleType type;
    union { int field_4; tagSYMBOL *local; };
    unsigned char kind;                              // +8
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    tagSYM *owner;                                   // +0xc
    tagSYM *field_10;
    int field_14;
    Tuple *field_18;
    char field_1c[0x24 - 0x1c];
    int size;                                        // +0x24
    int offset;                                      // +0x28, in the storage it shares
    char field_2c[0x34 - 0x2c];
    tagSYM *nextUndo;                                // +0x34
    union { tagWVMUNDOINFO *undoInfo; SymLifetimes *lifetimes; };    // +0x38
    char field_3c[0x64 - 0x3c];
};

// How many pointer temporaries are live at a definition or a last use, from the function's end backwards.
struct LivePoint {
    LivePoint *next;
    unsigned flags;                                  // +4, bit 0: a call comes before the next point
    int live;
};
// One definition of a pointer temporary, for undoing a common subexpression.
struct tagWVMUNDOINFO {
    tagWVMUNDOINFO *next;
    tagWVMUNDOINFO *nextSource;                      // +4
    Tuple *def;                                      // +8
    tagBLOCK *block;                                 // +0xc
    tagBLOCK *lastUseBlock;                          // +0x10
    LivePoint *begin, *end;                          // +0x14, +0x18
    unsigned uses;                                   // +0x1c
    int valueUses;                                   // +0x20, those not in an address
    unsigned position;                               // +0x24
    unsigned lastUse;                                // +0x28
    unsigned flags;                                  // +0x2c
};
enum { UNDO_NO = 1, UNDO_IN_LEA = 2, UNDO_SCALED = 4 };

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x1c - 8];
    Tuple *first;                                    // +0x1c
    Tuple *last;
    char field_24[0xb8 - 0x24];
    unsigned number;                                 // +0xb8
    char field_bc[0xd8 - 0xbc];
    unsigned char pressure;                          // +0xd8
};
struct tagFLOWGRAPH {
    tagBLOCK *firstBlock;
    tagBLOCK *lastBlock;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;                             // +8
    char field_c[0x48 - 0xc];
    unsigned firstLine;                              // +0x48
};

// A test for one of two kinds that keeps its mask in a local (docs/codegen.md).
static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Is it an integer (one of the base types 1 to 4)? The mask stays in a local here too.
static __forceinline int IsInteger(TupleType type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// The symbol's one definition, which the original reads again where a plain read would keep it (docs/codegen.md).
static __forceinline Tuple *DefOf(tagSYM *sym) { Tuple *def = sym->field_18; __assume(sym != 0); return def; }

// These two read the field before the assertion, which keeps the byte in a register for the test.
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline unsigned char PhiLiveOf(Tuple *t) { unsigned char live = t->phiLive; __assume(t != 0); return live; }

__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned pool, unsigned size);
