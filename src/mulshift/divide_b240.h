// What the signed and the unsigned rewrite of a divide by a constant (MsSignedDivide, MsUnsignedDivide) share.
#include "context.h"
#pragma once
#include "symbol.h"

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



typedef void (*InsertFn)(Tuple *, Tuple *);


tagSYM *SymMakeTmpVar(TupleType type);
void SymSetSyDef(tagSYM *sym, Tuple *definition);
Tuple *MsCreateMulHi(TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
int MsGenMulShift(Tuple *t);
Tuple *SzoRetypeLeaf(Tuple *t, TupleType type, int);

// EquivType is the body of src/fgopt/equivtype.cpp, CanEnreg a stand-in with the meaning of src/tupleType/canenreg.cpp
// (it finds the index itself). With them the link sees that the address they are given is not kept, and the type's stack
// slot is free for another value after the last of these calls.
extern const int g_10002820[42];
unsigned char TyMdCanEnReg(TupleType type);

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}
__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = bits & 0x1f;
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

// The body from src/mdmisc/matches.cpp: with it the link sees that edx is left alone, and the divides keep the
// quotient there over the call, as the original does.
__declspec(noinline) int MdmPutShorteningConverts()
{
    if (tlsContext.managed != 0)
        return 1;
    return tlsContext.putShorteningConverts;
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
