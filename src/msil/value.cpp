// MSIL opcodes that produce a new tuple from operand tuples.
#include "fleet/tuple_s026.h"

// @ 0x101ff830 open other: the intrinsic opcode and helper-call argument order are inferred from the disassembly
Tuple * __fastcall MSILNewArr(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fc0d0 open regalloc: the original reloads the source tuple through a spilled pointer between helper calls
Tuple * __fastcall MSILCast(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = second->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x102006a0 open other: the constant TupleType comes from g_103fa184 and the exact conversion sequence is uncertain
Tuple * __fastcall MSILRefAnyType(Tuple *first, Tuple *second)
{
    TupleType ty = tls_dca0;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    return reg;
}

// @ 0x10200760 open other: the type test for TypedReference is not fully reconstructed
Tuple * __fastcall MSILRefAnyVal(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101f9fa0 open type: the pointer-to-int conversion and the MakeIndir argument list are not fully reconstructed
Tuple * __fastcall MSILAddrToIndir(Tuple *first, TupleType ty, unsigned char *psecond, int *pint, Tuple *where)
{
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101ff8f0 open other: the constructor/this conversion sequence for newobj is not fully reconstructed
Tuple * __fastcall MSILNewObj(tagCILMETASCOPE *scope, Tuple *first, Tuple *second, Tuple *third, tagFUNC *func)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, third);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, third);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fa2e0 open other: the boxed-type constant and the runtime helper call are not fully reconstructed
Tuple * __fastcall MSILBox(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = tls_dca0;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fc640 open other: the conversion opcode and the two integer arguments are not fully decoded
Tuple * __fastcall MSILConv(Tuple *first, TupleType ty, Tuple *second, int a, int b, tagFUNC *func)
{
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, second);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, second);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fc7a0 open other: the cpobj element-type handling is not fully reconstructed
Tuple * __fastcall MSILCpObj(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fa100 open regalloc: the binary-operator opcode selection uses a chain this build does not reproduce
Tuple * __fastcall MSILBinaryOp(Tuple *first, unsigned long op, Tuple *where, int a, int b)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, where->type, where, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(op, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x10200a00 open other: the shift-count conversion and opcode choice are not fully decoded
Tuple * __fastcall MSILShift(Tuple *first, unsigned long op, Tuple *where, int amount)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(op, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fc860 open other: the block-copy size expression is not fully reconstructed
Tuple * __fastcall MSILCpblk(Tuple *first, Tuple *second, unsigned char *pdata, int *psize)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, first);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, first);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}
