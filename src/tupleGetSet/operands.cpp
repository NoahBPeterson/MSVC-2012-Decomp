#include "tuple.h"

// @ 0x100e0690 exact
Tuple *Tuple::get_src()
{
    return src;
}

// @ 0x100e0160 exact
Tuple *Tuple::get_dst()
{
    return dst;
}

// @ 0x10079770 exact
Tuple *Tuple::get_ud_link()
{
    return ud_link;
}

// @ 0x10102020 exact
Tuple *Tuple::get_condSetterList()
{
    return condSetterList;
}

// @ 0x100dfd90 exact
tagSYM *Tuple::get_sym()
{
    return sym;
}

// @ 0x100deab0 exact
tagSYM *Tuple::get_reg()
{
    return reg;
}

// @ 0x101036c0 exact
unsigned long Tuple::get_opcode()
{
    return opcode;
}

// @ 0x100dfd80 exact
unsigned char Tuple::get_kind()
{
    return kind;
}

// @ 0x101ab4f0 exact
unsigned short Tuple::get_intrinNum()
{
    return intrinNum;
}

// @ 0x101a4060 exact
TupleType &Tuple::get_tupleType()
{
    return type;
}

// @ 0x10175300 exact
unsigned short Tuple::get_tupleTypeSize()
{
    return type.bits & 0xfff;
}

// @ 0x10048420 exact
void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (flags & 0x7f) | (value << 7);
}

// The same bit of another kind of tuple. The linker keeps one copy of the two.
void Tuple::set_wasZeroTripTested(unsigned char value)
{
    flags = (flags & 0x7f) | (value << 7);
}

// @ 0x1008f5b0 exact
void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}
