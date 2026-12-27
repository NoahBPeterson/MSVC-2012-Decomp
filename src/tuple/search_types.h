#include "context.h"
#pragma once
struct tagBV;
struct tagSYM {
    char field_0[12];
    tagSYM *base;
    char field_10[16];
    int number;
    long size, offset;
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    unsigned short field_e;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, symbolTag;
    union { tagSYM *sym; tagBV *regs; };
    union { tagSYM *reg; __int64 value; };
    Tuple *src, *dst;

    unsigned IsMemRef() const { return (1u << kind) & 0x60; }
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
    static Tuple *FindDstSym(Tuple *, tagSYM *);
    static Tuple *FindPrevLabelOrInstr(Tuple *);
    static unsigned long FindPrevLineOffset(Tuple *);
    static Tuple *ReassociateSymbolTagSearchBackward(Tuple *, tagSYM *, tagSYM *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static void AttachInstrMemRefRegs(Tuple *);
    static void DetachInstrMemRefRegs(Tuple *);
    static void RemoveVolatilePASes(Tuple *, int);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDstVolatile(Tuple *, Tuple *, int, Tuple *, int);
    static int ReadsVolatile(Tuple *);
    static int HasVolatile(Tuple *);
    static Tuple *AppendSrcSymSet(Tuple *, unsigned);
    static Tuple *AppendDstSymSet(Tuple *, unsigned);
    static void AddVolatilePAS(Tuple *, int, Tuple *(__fastcall *)(Tuple *, unsigned));
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static __int64 FixIval(__int64, TupleType);
};
