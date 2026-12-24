// What the expansions of the block intrinsics (memcpy, memset and the counted moves and fills) use: tuples, types and
// the functions that make them.
#pragma once
#include "accessors.h"

struct tagSYMBOL;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { IntegerType = 1, UnsignedType = 2, XmmType = 0xc };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
    // noalias: the call does not keep the address, so a TupleType's stack slot is free again after its last use.
    __declspec(noalias) void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    unsigned bits;                                 // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(TyBaseType base, int size) { Init(base, size, DefaultAlign); }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    static bool EquivType(const TupleType &, const TupleType &);
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;                         // 0x08
    char field_9[0xf];
    Tuple *definition;                             // 0x18
    char field_1c[8];
    unsigned size;                                 // 0x24
    char field_28[0x3c];
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short labelFlags;                     // 0x47
};
#pragma pack(pop)

// Tuple::kind
enum { KIND_VAR = 3, KIND_CONST = 7 };
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    char field_14[4];
    Tuple *prev;                                   // 0x18
    char field_1c[8];
    tagSYM *sym;                                   // 0x24
    union {
        struct {
            tagSYM *reg;                           // 0x28
            tagSYMBOL *label;                      // 0x2c
        };
        unsigned __int64 value;
    };
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    char field_38[8];
    unsigned short elementSize;                    // 0x40: signed where it is used
    char field_42[6];
    unsigned short intrinNum;                      // 0x48

    unsigned char get_kind();
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Unlink(Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *replacement);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *ChangeToCall(Tuple *, unsigned long opcode, Tuple *address, unsigned char);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *target, Tuple *flags, Tuple *,
                             Insertion, Tuple *where);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned pasIndex,
                            unsigned char);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeUserAddr(tagSYMBOL *);
};

extern const unsigned long SymExtractOpcode[];
extern TupleType g_103fa5c4, g_103fa5cc, g_103fa5dc, g_103fa5e8, g_103fa608;

struct tagMOD {
    char field_0[0x363];
    unsigned char fastUnaligned;                   // 0x363: the target moves unaligned XMM data fast
};
// The thread's state from its byte 8 on.
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;                                // 0x850 of the thread's block
    char field_84c[0xdc98 - 0x84c];
    unsigned addressType;                          // 0xdca0: a TupleType, which cannot be a thread variable
    char field_dc9c[0x113ec - 0xdc9c];
    tagSYM *registers;                             // 0x113f4
};
extern __declspec(thread) ThreadState tls_8;

int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *, Tuple **const args);
int CgiGetBlockIntrinArgAlign(Tuple *, Tuple *, int, int);
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
Tuple *CgiSetupRepeatedPatternForBlockInit(Tuple *, TupleType, Tuple *where);
Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **const args);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoLowerCall(Tuple *);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMoveOpcode(TupleType);
unsigned long LoUnalignedMoveOpcode(TupleType);
__declspec(noalias) int MscCheckForLargeTypeCoverage(tagSYM *, int *);  // noalias: as for Init
unsigned MscGetDstPasIndex(Tuple *);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned long PpZeroExtendPeepGetOpCode(int size);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymMakeTmpVar(TupleType);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYMBOL *libentry(const char *name, int, unsigned long);
tagSYMBOL *newlabel();

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

// The size of the elements that a counted move or fill counts. The assertion keeps the unsigned read apart from the
// extension, as in the original.
static __forceinline int ElementSize(Tuple *instr)
{
    unsigned short size = instr->elementSize;
    __assume(instr != 0);
    return (short)size;
}

CHECKED_READ(value)
