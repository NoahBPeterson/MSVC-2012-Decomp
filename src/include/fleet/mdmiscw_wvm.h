// The types that the managed-code (MSIL) lowering functions of mdmiscw.obj share: Wvm*.cpp in src/mdmiscw/.
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "module.h"
#include "symbol.h"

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
enum { SYMBOL_HAS_TOKEN = 0x200000, SYMBOL_HAS_CORSIG = 0x2000000 };



// The operators of the MSIL back end.
enum {
    OP_LEA = 0x114, OP_CAST = 0x510, OP_CONVERT = 0x514, OP_PHI = 0x529, OP_ADD = 0x52c, OP_SUB = 0x52d,
    OP_SHL = 0x52e, OP_MUL = 0x530, OP_OMP_REGION = 0x579,
};
enum { KIND_SYM = 2, KIND_ADDRESS = 5, KIND_INTCONST = 7, KIND_CALL = 0xe, KIND_ENTRY = 0x17, };

struct tagWVMUNDOINFO;
struct SymLifetimes {
    SymLifetimes *next;
    tagBV *defs;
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
static __forceinline Tuple *DefOf(tagSYM *sym) { Tuple *def = sym->definition; __assume(sym != 0); return def; }

// These two read the field before the assertion, which keeps the byte in a register for the test.
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline unsigned char PhiLiveOf(Tuple *t) { unsigned char live = t->phiLive; __assume(t != 0); return live; }

__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned pool, unsigned size);
