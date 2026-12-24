// build: /GS
// Functions for batch 213: OptPopLengthConvert (optimize.obj), CoffTerm (coffemit.obj) and
// RdrOpEq (reader.obj), reconstructed from their disassembly. Each object sees its own layout
// of the shared records, so every function declares what it needs here.
#include "coffemit.h"
#include <stdio.h>

// ---------------------------------------------------------------------------
// Shared back-end records
// ---------------------------------------------------------------------------

struct tagSYM;

class Tuple;

enum tagMEMPOOL { POOL_0 = 0 };

enum TyBaseType { TY_BASE_CHAR = 1, TY_BASE_INT = 2 };
enum TyFEAlign { TY_FE_ALIGN_UNKNOWN = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11 the size, 12..16 the base type

    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend Tuple *OptPopLengthConvert(Tuple *, Tuple *, Tuple *);
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union {
        tagSYM *sym;                                // 0x24
        unsigned char mode;                         // 0x24 of an instruction: 2 a pure expression
    };
    union {
        __int64 value;                              // 0x28 of a constant: its value
        struct { int valueLo; int valueHi; };        // its two halves
        struct { tagSYM *reg; tagSYM *indirectSym; } f;
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    union {
        Tuple *condSetterList;                      // 0x3c of a branch: its condition setters
        unsigned char conditionCode;                // 0x3c of a kind 0x10 use: the condition code
    };

    static void __fastcall DetachInstrMemRefRegs(Tuple *t);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *__fastcall CopyList(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Free(Tuple *t);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
};

// The compiler's thread-local state from the start of the thread's block.
struct OptState {
    char field_0[0xf6e8];
    Tuple *statement;                               // 0xf6e8: the return or branch whose tree is optimised, else 0
};
extern __declspec(thread) OptState tls_0;

// ---------------------------------------------------------------------------
// OptPopLengthConvert (optimize.obj): shorten a conversion that feeds a binary
// operator, a shift or a compare.
// ---------------------------------------------------------------------------

Tuple *__fastcall OptTryBinPopCvt(Tuple *, Tuple *, TupleType, Tuple *);
Tuple *__fastcall OptLiftSrc(Tuple *, Tuple *);
Tuple *__fastcall OptInsertConvert(Tuple *, Tuple *, TupleType);
Tuple *__fastcall OptPopCvt(Tuple *, Tuple *, TupleType, Tuple *);
int __fastcall OptHoistOutSideEffect(Tuple *);

enum { OPAND = 0x531, OPOR = 0x532, OPXOR = 0x533, OPSHR = 0x537, OPCMP = 0x53d, OPCONVERT = 0x514 };

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline Tuple *SrcOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}
static __forceinline Tuple *Statement()
{
    return *(Tuple *volatile *)&tls_0.statement;    // the original reads it again after the test
}
static __forceinline int SizeOf(TupleType type)
{
    int size = type.bits & 0xfff;
    return size;
}
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    return mask;
}

// @ 0x1004bbf0 open 93% regalloc: the original spills conv, both sizes and keeps t in edi, the base types in ebx and eax; it makes the 1 of the shifts and compares anew each time (ours keeps it in a register); `blockmove L0 off` gives its second copy of the first OptTryBinPopCvt call. layout: the 75-byte cold piece
Tuple *__fastcall OptPopLengthConvert(Tuple *t, Tuple *conv, Tuple *parent)
{
    Tuple *src = conv->src;
    TupleType srcType = src->type;
    TupleType type = t->type;
    unsigned short tSize = type.bits & 0xfff;
    unsigned short srcSize = srcType.bits & 0xfff;
    if (srcSize > tSize)
        return 0;
    unsigned srcBase = srcType.BaseType();
    if (!((1u << srcBase) & 0x1e))
        return 0;
    unsigned tBase = type.BaseType();
    if (!((1u << tBase) & 0x1e))
        return 0;
    switch ((unsigned)t->opcode) {
    case OPAND:
    case OPOR:
    case OPXOR:
        return OptTryBinPopCvt(t, conv, srcType, parent);
    case OPSHR:
        if ((srcBase == 1) != (tBase == 1)) {
            if (srcBase != 2 || srcSize == tSize)
                return 0;
        }
        if (conv != t->src)
            return 0;
        if (tSize > 4) {
            if (KindOf(NextOf(t->src)) != 7)
                return 0;
            if (ValueOf(NextOf(t->src)) >= (int)(SizeOf(srcType) << 3) && srcBase == 2) {
                Tuple *zero = Tuple::MakeIntConst(srcType, 0);
                OptHoistOutSideEffect(conv->src);
                Tuple::ReplaceSrc(conv, conv->src, zero);
                return 0;
            }
            if (NextOf(SrcOf(t))->value >= 0x20)
                return 0;
        }
        {
            Tuple *cvt = OptInsertConvert(NextOf(SrcOf(t)), t, srcType);
            if (!IsLeaf(cvt)) {
                Tuple::DetachInstrMemRefRegs(cvt);
                cvt->mode = 2;
            }
            return OptPopCvt(t, conv, srcType, parent);
        }
    case OPCMP: {
        unsigned char cc;
        if (parent) {
            cc = parent->conditionCode;
        } else {
            if (!tls_0.statement)
                return 0;
            cc = Statement()->condition & 0x1f;
        }
        if (cc != 1 && cc != 2) {
            if (tSize > srcSize && tBase == 2 && srcBase == 1)
                return 0;
            if (tSize == srcSize)
                return 0;
            if (tBase == 2 && srcBase == 1)
                srcType = TupleType(TY_BASE_INT, srcSize, (TyFEAlign)tSize);
        }
        if (t->src->opcode == OPCONVERT && t->src->next->opcode == OPCONVERT) {
            Tuple *x = t->src;
            if (x == conv)
                x = x->next;
            TupleType other = x->src->type;
            TupleType own = src->type;
            unsigned ownBase = own.BaseType();
            if ((ownBase == 1) != ((other.bits & 0x1f000) == 0x1000)) {
                if (ownBase == 2)
                    return 0;
                if ((own.bits & 0xfff) <= (other.bits & 0xfff))
                    return 0;
            }
        }
        Tuple *r = OptTryBinPopCvt(t, conv, srcType, parent);
        if (r && r != t) {
            OptLiftSrc(r, parent);
            return t;
        }
        return r;
    }
    }
    return 0;
}

