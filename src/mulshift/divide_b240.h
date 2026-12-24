// What the signed and the unsigned rewrite of a divide by a constant (MsSignedDivide, MsUnsignedDivide) share.
#pragma once

enum {
    OP_COPY = 0x510,
    OP_CONVERT = 0x514,
    OP_ADD = 0x52c,
    OP_SUB = 0x52d,
    OP_MUL = 0x52e,
    OP_REM = 0x535,
    OP_SHR = 0x537,
};
enum { REG_TEMP = 0x4fb };
enum { OPERAND_VOLATILE = 0x100 };
enum tagMEMPOOL { MEMPOOL_0 };

class Tuple;

class TupleType {
public:
    unsigned bits;                              // the size in the low 12 bits, then the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int CanEnreg() const;
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *equiv;                              // 0x0c
    tagSYM *nextEquiv;                          // 0x10
    int field_14;
    Tuple *definition;                          // 0x18
};

typedef void (*InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;
    unsigned short field_e;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    unsigned operandFlags;                      // 0x1c
    int field_20;
    tagSYM *sym;                                // 0x24
    __int64 value;                              // 0x28
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, InsertFn insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *Volatilize(Tuple *t, int);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Remove(Tuple *t, int how);
    static void Free(Tuple *t);
};

tagSYM *SymMakeTmpVar(TupleType type);
void SymSetSyDef(tagSYM *sym, Tuple *definition);
Tuple *MsCreateMulHi(TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
int MsGenMulShift(Tuple *t);
Tuple *SzoRetypeLeaf(Tuple *t, TupleType type, int);

// The thread's state from offset 0xe0 on, where the link of one file puts it.
struct ThreadState {
    char field_e0[0xdcd8 - 0xe0];
    int field_dcd8;
    char field_dcdc[0x123f4 - 0xdcdc];
    int field_123f4;
};
extern __declspec(thread) ThreadState tls_e0;

// The body from src/mdmisc/matches.cpp: with it the link sees that edx is left alone, and the divides keep the
// quotient there over the call, as the original does.
__declspec(noinline) int MdmPutShorteningConverts()
{
    if (tls_e0.field_123f4 != 0)
        return 1;
    return tls_e0.field_dcd8;
}

// The link sees that Remove ignores its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

// A new temporary: a register if the type fits into one. The original keeps the type in a register and a second copy of
// it on the stack, for the calls that take its address.
static __forceinline Tuple *MakeTmp(const TupleType &type, const TupleType &typeInMemory)
{
    if (typeInMemory.CanEnreg())
        return Tuple::MakeReg(REG_TEMP, type, SymMakeTmpVar(type), 0);
    return Tuple::MakeTmpVar(type);
}

// Copies the dividend to a temporary of the given type, converting it if its own type is another.
static __forceinline Tuple *CopyToTmp(const TupleType &type, const TupleType &typeInMemory, Tuple *x,
                                       Tuple *where)
{
    Tuple *tmp = MakeTmp(type, typeInMemory);
    unsigned long opcode = TupleType::EquivType(x->type, typeInMemory) ? OP_COPY : OP_CONVERT;
    __assume(opcode != 0);          // keeps the call in front of the next one's arguments
    Tuple *copy = Tuple::MakeUnary(opcode, type, tmp, x, Tuple::InsertBefore, where);
    if (x->operandFlags & OPERAND_VOLATILE)
        Tuple::Volatilize(copy, 0);
    return copy->dst;
}

// The mask kept in a local and returned by value makes the compiler emit the full-width `and eax, 6`.
static __forceinline int TmpRegKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void SetDefinition(Tuple *dst, Tuple *def)
{
    if (TmpRegKindMask(dst) && dst->sym->definition) {
        tagSYM *sym = dst->sym;
        if (sym->equiv->nextEquiv)
            SymSetSyDef(sym, def);
        else
            sym->definition = def;
    }
}

// The remainder of x / divisor from the quotient.
static __forceinline Tuple *RemainderOf(const TupleType &type, Tuple *x, Tuple *quotient, Tuple *t)
{
    Tuple *product = Tuple::MakeTmpBinary(OP_MUL, type, quotient->dst, t->src->next, Tuple::InsertBefore, t);
    MsGenMulShift(product);
    return Tuple::MakeTmpBinary(OP_SUB, type, x, product->dst, Tuple::InsertBefore, t);
}

// Moves the result into the destination of the divide and drops the divide.
static __forceinline void ReplaceDivide(const TupleType &type, Tuple *result, Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *def;
    if (IS_WORD_SIZE(dst->type.Size()))
        def = Tuple::MakeUnary(OP_COPY, type, dst, result->dst, Tuple::InsertBefore, t);
    else if (MdmPutShorteningConverts())
        def = Tuple::MakeUnary(OP_CONVERT, dst->type, dst, result->dst, Tuple::InsertBefore, t);
    else
        def = Tuple::MakeUnary(OP_COPY, dst->type, dst,
                               SzoRetypeLeaf(Tuple::Copy(result->dst, MEMPOOL_0), dst->type, 0),
                               Tuple::InsertBefore, t);
    SetDefinition(dst, def);
    Tuple::Remove(t, 0);
}
