// Types and declarations for the lowering of managed code (lowerw.obj).
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "module.h"
#include "symbol.h"
#include "accessors.h"
#include "context.h"

enum tagSSR_TYPE { SSR_ONE = 1 };
enum tagMEMPOOL { FunctionPool = 0, LivenessPool = 9 };

struct tagCALLSIGNATURE;
struct s_realt { char field_0[4]; };         // the start of a real constant
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;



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


struct tagCORSIG {
    int length;
    unsigned char data[1];
};
struct tagCILMETASCOPE;
struct tagOOHASH;

struct FuncInfo {
    char field_0[4];
    tagSYMBOL *descriptor;
    tagCORSIG *signature;
    char field_c[8];
    signed char state;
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


struct FlowGraph { tagBLOCK *first, *last; };

struct tagINTR_INFO {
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
extern const tagINTR_INFO Intrin_attrs[3086];
extern TupleType g_103f99c4;               // void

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
