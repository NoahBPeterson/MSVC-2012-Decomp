// Types and declarations for the lowering of managed code (lowerw.obj).
#pragma once
#include "accessors.h"

enum tagSSR_TYPE { SSR_ONE = 1 };
enum tagMEMPOOL { FunctionPool = 0, LivenessPool = 9 };

struct tagCALLSIGNATURE;
struct s_realt { char field_0[4]; };         // the start of a real constant
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, 12..16: the base type
    int GetIndex() const;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { KIND_BLOCK = 0x19 };                 // Tuple::kind
enum { TUPLE_IS_INSTR = 1 };                // Tuple::flags

// The values low..high of a switch jump to `label`; the ranges are in ascending order.
struct SwitchCase {
    int field_0;
    SwitchCase *next;
    char field_8[8];
    int low, high;
    class Tuple *label;
};

struct tagCALLSIGNATURETYPE {
    TupleType type;
    int size;
    tagCALLSIGNATURETYPE() : size(0) {}
    __forceinline tagCALLSIGNATURETYPE(TupleType t) : type(t), size(0) {}
};

class Tuple {
public:
    typedef void Insert(Tuple *where, Tuple *t);

    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e;
    unsigned char condition;                // bits 0..4: the relation
    TupleType type;
    char field_14[4];
    Tuple *prev;
    union {
        unsigned operandFlags;
        struct {
            char field_1c[2];
            unsigned char field_1e;
        };
    };
    unsigned short line;
    char field_22[2];
    union {
        tagSYM *sym;
        tagSYMBOL *symbol;
        s_realt real;                       // of a floating-point constant
        struct {
            char field_24[2];
            unsigned char lineFlags;        // bit 0: a warning may have been given for the line already
        };
    };
    union {
        int field_28;
        __int64 constant;
        tagBLOCK *owner;
        struct {
            char field_28_[4];
            int ehState;                    // the same in instructions of one region
        };
    };
    Tuple *src, *dst;
    char field_38[4];
    union {                                 // what an instruction or operand of its kind needs
        unsigned char alignment;            // the logarithm plus one
        int field_3c;
        Tuple *defaultLabel;
        tagSYMBOL *function;
        unsigned char relation;
        Tuple *label;
        struct tagSEHINFO *sehInfo;
        struct tagEXCEPTINFO *exceptInfo;
        struct EhInfo *ehInfo;
    };
    union {
        SwitchCase *cases;
        struct {                            // of a call
            unsigned char convention;
            unsigned char callFlags;
        };
    };
    char field_44[4];
    unsigned short intrinNum;

    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long, Tuple *, unsigned char);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *);
    static Tuple *FindNext(Tuple *, unsigned char kind);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *);
    static Tuple *FindNextUseBB(Tuple *, tagSYM *);
    static Tuple *FindPrev(Tuple *, unsigned char kind);
    static Tuple *FindPrevInstrBB(Tuple *);
    static Tuple *FindSrcSym(Tuple *, tagSYM *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static tagCALLSIGNATURE *GetCallSignature(Tuple *);
    static int HasVolatile(Tuple *);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc1(Tuple *, Tuple *);
    static void InvertCBranch(Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *target, Tuple *, Tuple *, Insert *, Tuple *where);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *dst, Tuple *src, Tuple *size, Insert *, Tuple *where);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *dst, Tuple *src, Insert *, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert *, Tuple *where);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert *, Tuple *where);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *src, Insert *, Tuple *where);
    static unsigned char IsStatementRoot(Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static void Remove(Tuple *, int);
    static void RemoveBranch(Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveSwitch(Tuple *);
    static void RemoveVolatilePASes(Tuple *, int);
    static void ReplaceBranchTarget(Tuple *, Tuple *target, int);
    static Tuple *ReplaceDst(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceSrcMemOpt(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *Volatilize(Tuple *, int);
};

struct tagCORSIG {
    int length;
    unsigned char data[1];
};
struct tagCILMETASCOPE;
struct tagOOHASH;
struct tagMOD {
    char field_0[0x2f4];
    char metaScope[0x34];                   // a tagCILMETASCOPE
    tagOOHASH *types;
    char field_32c[0x6c];
    unsigned flags_398;
};

struct FuncInfo {
    char field_0[4];
    tagSYMBOL *descriptor;
    tagCORSIG *signature;
    char field_c[8];
    signed char state;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    const char *name;
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;                         // +0x20
    char field_24[0x10];
    unsigned char labelKind;                // +0x34
    unsigned char field_35;
    unsigned char field_36;
    union {                                 // +0x37
        Tuple *ehRegion;
        Tuple *label;
    };
    unsigned attributes;                    // +0x3b
    unsigned char field_3f;                 // bit 5: which of its signatures counts
    unsigned char field_40;
    union {
        struct {
            char field_41[4];
            unsigned long field_45;
        };
        struct {
            char field_41_[3];
            unsigned long returnSize;       // +0x44
        };
    };
    char field_49[4];
    unsigned long token;                    // +0x4d
    union {
        struct {
            char field_51[4];
            tagCORSIG *signature;           // +0x55
        };
        struct {
            char field_51_[3];
            FuncInfo *function;             // +0x54
        };
    };
    char field_59[3];
    unsigned long key;                      // +0x5c
    char field_60[0x2c];
    unsigned char field_8c;
    char field_8d[0xd];
    tagSYMBOL *nativeEntry;                 // +0x9a

    // The assumptions keep the extracted bits as values of their own, as the original does.
    unsigned attribute(int bit) const
    {
        unsigned value = attributes >> bit & 1;
        __assume(value <= 1);
        return value;
    }
    unsigned char storageClass() const
    {
        unsigned value = flags & 0xc;
        __assume(value <= 0xc);
        return value;
    }
    unsigned char isManaged() const
    {
        unsigned char value = field_8c >> 4 & 1;
        __assume(value <= 1);
        return value;
    }
};
#pragma pack(pop)

struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;
    unsigned char storage;
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    tagSYM *base, *nextEquiv;
    char field_14[4];
    Tuple *definition;
    char field_1c[4];
    unsigned long index;
    long size, offset;
    char field_2c[4];
    unsigned char alignment;                // the logarithm plus one
};
CHECKED_READ(constant)
CHECKED_READ(definition)
CHECKED_READ(flags)
CHECKED_READ(intrinNum)
CHECKED_READ(kind)
CHECKED_READ(line)
CHECKED_READ(next)
CHECKED_READ(symbol)

struct tagCALLDESCR {
    int field_0;
    tagCALLSIGNATURE *signature;
    tagSYMBOL *callee;
    int field_c;
};

struct tagBV {
    void *head;
    unsigned char pool;
};

struct FlowArc {
    FlowArc *next;
    int field_4, field_8;
    tagBLOCK *target;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    FlowArc *successors;
    char field_10[8];
    unsigned flags;
    Tuple *begin, *end;
    tagBV *gen, *kill, *liveIn, *liveOut;
};

struct FlowGraph { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    FlowGraph *graph;
    char field_c[0x3c];
    int firstLine;
    char field_4c[0x98];
    union {
        unsigned flags;                     // +0xe4
        struct {
            unsigned field_e4 : 16;
            unsigned endsInTailCall : 1;    // its calls get the prefix instruction 0x61e
        };
    };
};

struct INTRINSIC {
    char field_0[0x10];
    unsigned flags;
    int field_14;
};

enum CorElementType {
    ELEMENT_TYPE_I4 = 8, ELEMENT_TYPE_I8 = 0xa, ELEMENT_TYPE_R8 = 0xd, ELEMENT_TYPE_STRING = 0xe, ELEMENT_TYPE_BYREF = 0x10, ELEMENT_TYPE_VALUETYPE = 0x11,
    ELEMENT_TYPE_ARRAY = 0x14, ELEMENT_TYPE_SZARRAY = 0x1d
};

extern TupleType g_103fa10c, g_103fa110, g_103fa114, g_103fa118, g_103fa11c;    // integers
extern TupleType g_103fa120, g_103fa124, g_103fa128, g_103fa130, g_103fa134;
extern INTRINSIC g_102e7678[];
extern TupleType g_103f99c4;               // void
// The thread's compiler state, for functions that take its address first.
struct TLSSTATE {
    char field_0[0x848];
    tagMOD *module;                         // tls_850
    char field_84c[0xdcec - 0x84c];
    int field_dcec;                         // tls_dcf4
    char field_dcf0[0x12430 - 0xdcf0];
    Tuple *position;                        // tls_12438
};
extern __declspec(thread) TLSSTATE tls_8;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_dcb0;         // the current line of the file
extern __declspec(thread) int tls_dcbc;         // the same, counted from the first line of the function
extern __declspec(thread) tagFUNC *tls_dccc;    // the function being compiled
extern __declspec(thread) Tuple *tls_12438;     // where WvmMakeInstr puts new instructions
extern __declspec(thread) bool tls_1243c;

char *getmem(unsigned pool, unsigned size);
int to_be_emitted(tagSYMBOL *, int);
void assert(const unsigned short *, int);
tagSYMBOL *CiGetFormalDescrSym(tagSYMBOL *, int);
tagSYMBOL *libentry(const char *, int, unsigned long);
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
tagSYMBOL *__cdecl GetCorMethodSym(const unsigned short *, const unsigned short *, char, char *, tagCORSIG *, int, ...);
void SSSetBESym(tagSYMBOL *, tagSYM *);
void SymFree(tagSYM *);
tagSYM *SymMakeTmpReg(TupleType);
void SymSetSyDef(tagSYM *, Tuple *);
void SymPromoteTmpvar(tagSYM *, int);

void WvmMdMakeUnmanagedThunkNativeEntry(tagSYMBOL *);
tagCORSIG *WvmGetTypeSigCallSrc(Tuple *);
tagCORSIG *WvmGetTypeSigSrc(Tuple *);
void WvmLoAddr(tagFUNC *, Tuple *);
void WvmLoBranch(tagFUNC *, Tuple *);
void WvmLoCall(tagFUNC *, Tuple *);
void WvmLoCompare(tagFUNC *, Tuple *);
void WvmLoExcept(tagFUNC *, Tuple *);
void WvmLoIntrin(tagFUNC *, Tuple *);
void WvmLoMBUnary(tagFUNC *, Tuple *);
void WvmLoOperandAddr(tagFUNC *, Tuple *);
void WvmLoOvCheck(tagFUNC *, Tuple *);
void WvmLoPopState(tagFUNC *, Tuple *);
void WvmLoQuestion(tagFUNC *, Tuple *);
void WvmLoReturn(tagFUNC *, Tuple *);
void WvmLoLoadSym(Tuple *);
void WvmLoStoreSym(Tuple *);
void WvmLoSymbolAddr(Tuple *);
void WvmLoSwitch(tagFUNC *, Tuple *, unsigned char);
void WvmLoUnary(tagFUNC *, Tuple *);
void WvmLoBinary(tagFUNC *, Tuple *, int);
void WvmLoExpr(tagFUNC *, Tuple *);
void WvmLoEntry(tagFUNC *, Tuple *);
void WvmLoExit(tagFUNC *, Tuple *);
void WvmLoInit(tagFUNC *);
void WvmLoIntConst(Tuple *);
void WvmLoLabel(Tuple *);
void WvmLoMoveOpcode(tagFUNC *, Tuple *);
void WvmLoOperand(tagFUNC *, Tuple *);
void WvmLoStatement(tagFUNC *, Tuple *);
void WvmLoPreprocess(tagFUNC *);
void WvmLoTerm(tagFUNC *);
void WvmMoveTuple(Tuple *);
Tuple *WvmMakeBranch(unsigned long, TupleType, unsigned char, Tuple *);
Tuple *WvmMakeIndirLoadStore(TupleType, unsigned char alignment, int isVolatile, int isLoad);
Tuple *WvmMakeCall(unsigned long, TupleType, Tuple *, unsigned char, tagCALLDESCR *);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
void WvmMakeUnaligned(TupleType, int alignment);
void WvmPromoteStructTemp(Tuple *, tagCORSIG *);
int WvmSigIsET(tagCORSIG *, CorElementType);
unsigned char WvmSymRequiresIndir(tagSYM *);
unsigned long WvmMapCondcodeToOpcode(Tuple *, TupleType);
Tuple *WvmMakeInstr(unsigned long, TupleType);

// The mask of the test survives as the result (docs/codegen.md).
static __forceinline int LeafKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

static __forceinline int BitsOf(const TupleType &type)
{
    int size = type.bits & 0xfff;
    int bits = size << 3;
    __assume(size <= 0xfff);                // keeps the size as a value of its own
    return bits;
}
