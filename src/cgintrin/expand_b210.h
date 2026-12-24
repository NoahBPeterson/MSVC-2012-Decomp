// What the expansions of whole intrinsics use: CgiMemcmpLoop, CgiMemcmp, CgiUnrollBlockIntrin and CgiExpandMMIntrin.
#pragma once
#include "accessors.h"
typedef unsigned short wchar16;
struct tagSYM;
class Tuple;

enum TyBaseType { TyPointer = 0, TyInteger = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };
struct tagSYMBOL;

class TupleType {
    // noalias: the original was linked as a whole program, so the compiler knew that Init keeps no pointer to the type.
    __declspec(noalias) void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TyAlignDefault); }
    TyBaseType BaseType() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    int IsCompatibleWith(TupleType) const;
    static bool EquivType(const TupleType &, const TupleType &);
};
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    char field_9[2];
    unsigned char field_b;
    tagSYM *root;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *def;
    char field_1c[8];
    long size;
    long offset;
    char field_2c[4];
    unsigned char alignment;                        // log2 of the bytes, plus one
    char field_31[0x33];
};
struct tagFUNC {
    char field_0[0xe8];
    unsigned flags_e8;
};
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union {
        unsigned memFlags;
        struct {
            unsigned scale : 4;                     // log2 of what the index is multiplied with
            unsigned : 4;
            unsigned isVolatile : 1;
        };
    };
    int line;
    union {
        tagSYM *sym;
        unsigned pas;                               // of a symbol set: its index
        tagSYMBOL *target;                          // of a branch's label operand
    };
    union {
        struct { tagSYM *reg; union { tagSYM *indirect; tagSYMBOL *label; }; };
        __int64 value;
        struct { int valueLow, valueHigh; };
    };
    Tuple *src;
    Tuple *dst;
    char field_38[8];
    unsigned short fill;                            // 0x40: of a memset or a string store: the byte
    char field_42[6];
    unsigned short intrinNum;

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static void ChangeToExtract(Tuple *);
    static Tuple *PrependDst(Tuple *t, Tuple *leaf);
    static Tuple *PrependSrc(Tuple *t, Tuple *leaf);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *, Tuple *, Insertion,
                             Tuple *where);
    static void RemoveBranch(Tuple *);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc1(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *t, Tuple *leaf);
    static Tuple *InsertAfterLeaf(Tuple *t, Tuple *after, Tuple *leaf);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static int CmpLeafs(Tuple *, Tuple *);
    unsigned char get_kind();
    tagSYM *get_reg();
    static Tuple *MakeInstr(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeTmpInstrNoSrc(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned,
                            unsigned char);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Insertion,
                               Tuple *where);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakePhysRegTmpReg(unsigned long, TupleType);
    static Tuple *MakePhysRegTmpVar(unsigned long, TupleType);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;
    char field_3b[0xc];
    unsigned short flags_47;
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
// The types of constants, operands and the flags (g_103fa608).
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5dc, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa608;

// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0xdcec];
    int wvm;
};
extern __declspec(thread) char tls_8[];

tagSYMBOL *newlabel();
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetSrcNPasIndex(Tuple *, int);
unsigned MscGetDstPasIndex(Tuple *);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *CgiEnsureAlignedArg(Tuple *def, Tuple *arg);
extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(dst)
CHECKED_READ(sym)
CHECKED_READ(reg)
CHECKED_READ(intrinNum)

CHECKED_READ(def)

static __forceinline int IsWvm()
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    return state->wvm;
}

// Reads the kind into a register before the compare.
static __forceinline int IsKind(Tuple *t, int wanted)
{
    unsigned char kind = t->kind;
    return kind == wanted;
}
