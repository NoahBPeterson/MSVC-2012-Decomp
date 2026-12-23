// MSIL opcodes that load a value from an object, field or element.
#include "fleet/tuple_s026.h"

// @ 0x101fef60 open type: the virtual-function table lookup chain is not fully reconstructed
Tuple * __fastcall MSILLoadVirtFunc(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fec70 open other: the static-field symbol lookup is not fully reconstructed
Tuple * __fastcall MSILLoadStaticField(tagCILMETASCOPE *scope, Tuple *first, Tuple *second)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, second);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, second);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fe770 open other: the element type and index conversion are not fully decoded
Tuple * __fastcall MSILLoadElem(Tuple *first, TupleType ty, Tuple *index, int count)
{
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, index);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, index->type, index, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, index);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fe8f0 open type: the field-symbol class test and GC-pointer flag are not fully reconstructed
Tuple * __fastcall MSILLoadField(tagCILMETASCOPE *scope, Tuple *first, Tuple *second, Tuple *third)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, third);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, third);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}
