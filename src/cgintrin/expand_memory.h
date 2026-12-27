// What the expansions of va_start, the locked operations and the string instructions use: tuples, types, symbols and
// the functions that make them.
#pragma once
#include "accessors.h"
struct tagSYM;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TYBT_UNKNOWN = 0, TYBT_2 = 2 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned Size() const { return bits & 0xfff; }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;
    char field_9[0xf];
    Tuple *def;
    char field_1c[0x48];
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short flags_47;
};
#pragma pack(pop)

typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;                             // 2, 3: names a symbol; 7: a constant; 0xb: a symbol set
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned memFlags;
    int line;
    tagSYM *sym;
    union {
        struct { tagSYM *reg; tagSYMBOL *label; };
        __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *PrependDst(Tuple *t, Tuple *leaf);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *FindDefSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *flags, Tuple *compare,
                             Insertion, Tuple *where);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned pasIndex,
                            unsigned char);
    static Tuple *MakeInstr(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Insertion,
                               Tuple *where);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;
extern const unsigned long SymExtractOpcode[];
// The types of constants, operands and the flags (g_103fa608).
extern TupleType g_103fa5bc, g_103fa5dc, g_103fa5e8, g_103fa608;

struct tagMOD {
    char field_0[0x398];
    union {                                         // what the target is
        unsigned flags_398;
        unsigned char byte_398;
    };
};
// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) char tls_8[];
extern __declspec(thread) tagMOD *tls_850;          // ThreadState::module
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) tagSYM *tls_113f4;        // the machine registers

unsigned MscGetSrcPasIndex(Tuple *);
Tuple *CgiSetupXVal(TupleType, Tuple *value, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYMBOL *newlabel();
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymMakeTmpVar(TupleType);

// The size of a type, read through an accessor like the fields.
static __forceinline unsigned SizeOf(const TupleType &type)
{
    __assume(&type != 0);
    return type.bits & 0xfff;
}

CHECKED_READ(kind)
CHECKED_READ(sym)

// Reads the kind into a register before the compare.
static __forceinline int IsKind(Tuple *t, int wanted)
{
    unsigned char kind = t->kind;
    return kind == wanted;
}
