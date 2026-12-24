// The layouts and callees that the SSA peepholes share, declared as the public names of c2.dll give them.
#pragma once
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    // The size is read as 16 bits, as in the original.
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &a, const TupleType &b);
};

enum {
    KIND_REG = 1,
    KIND_SYM = 3,
    KIND_INDIR = 6,
    KIND_CONST = 7,
    KIND_BLOCK = 0x19,
    KIND_LABEL = 0x1a,
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c: 0x80 part of an address, 0x100 volatile
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    union {
        struct {
            tagSYM *reg;            // 0x28
            int field_2c;
        };
        struct {
            unsigned lo;
            unsigned hi;
        } word;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long offset;                    // 0x38

    // A constant's value.
    __forceinline __int64 Value() const { return *(const __int64 *)&word; }

    unsigned char get_kind();
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **leaf);
    static Tuple *FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **parent);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *by);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *by);
    static Tuple *ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *by);
    static void Remove(Tuple *t, int how);
    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static void RemoveSrc(Tuple *t, Tuple *leaf);
    static Tuple *ReplaceSrcVolatile(Tuple *t, Tuple *old, int wasVolatile, Tuple *by, int isVolatile);
    static int ReadsVolatile(Tuple *t);
    static Tuple *Volatilize(Tuple *t, int how);
    static int CmpLeafs(Tuple *a, Tuple *b);
};

// A symbol; those of the lists behind tls_1152c and tls_11534 are 0x64 bytes each.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9[3];
    tagSYM *base;                   // 0x0c
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int size;                       // 0x24
    int offset;                     // 0x28: in base
    int field_2c;
    int field_30;
    int field_34;
    Tuple *def;                     // 0x38
    Tuple *use;                     // 0x3c
    int defs;                       // 0x40
    unsigned uses;                  // 0x44: flags in PpOptimizeGlobalAddrs
    int field_48;
    int field_4c[6];
};

struct tagSYMCHUNK {
    tagSYMCHUNK *next;
    tagSYM *end;
    int field_8;
    tagSYM syms[1];                 // 0x0c
};

struct tagSYMTABLE {
    int field_0[4];
    tagSYMCHUNK *chunks;            // 0x10
};

struct tagBLOCK {
    int field_0[7];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    int field_0[2];
    tagBLOCKLIST *blocks;           // 0x08
    int field_c[15];
    int firstLine;                  // 0x48
};

struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;
extern const unsigned long SymExtractOpcode[];

unsigned long MapOpcode(unsigned long opcode);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char condition);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *SymMakeTmpVar(TupleType type);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
int MscCanReplaceMemWithReg(Tuple *t, Tuple *mem, tagSYM *sym, int);
int ItfPartialInterf(Tuple *a, Tuple *b);

int PpDstUsedInAddr(Tuple *t);
Tuple *PpIs1ShiftLeft(Tuple *t, Tuple *limit, Tuple **out, Tuple **sequence, int *count);
void PpNullUseTup(Tuple *t);
tagTUPLIST *PpAllocateTuplist(tagTUPLIST **freeList);
int PpAddrFold(Tuple *t);
void PpCreateSegOff(Tuple *t);
int PpExpandAddrMov(Tuple *t);
void PpEliminateMoves(Tuple *t);
void PpCommutativePeep(Tuple *t);
void PpLengthenImmeds(Tuple *t);
Tuple *PpZeroExtendPeep(Tuple *t);
int PpGenBitTest(Tuple *t, Tuple **next);
Tuple *PpExtraCompare(Tuple *t, tagSYM **sym, int, int, int *);
void PpGatherInfo(tagFUNC *func);
void PpOptimizeGlobalAddrs(tagFUNC *func);
void PpLocalCSE(tagFUNC *func);

// Whether a leaf is a register or symbol, or a memory reference. The mask stays in a variable: the original keeps
// the `and` instead of a `test`.
static __forceinline int IsRegOrSym(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsPowerOf2(unsigned __int64 value)
{
    return value > 0 && (value & (value - 1)) == 0;
}
