// build: ltcg
// Builders for the physical-register tuples of the `this` pointer and of the
// scratch thunk register used when materialising addresses.

#include "tuple.h"

extern TupleType g_103fa81c;   // the integer pointer TupleType shared by the md helpers

// Tuple for the register that holds `this` (register 2).
// @ 0x1008cf20 forced frame align pad
// the call); no local of this source makes the build reserve one
Tuple *__fastcall md_create_this(unsigned char)
{
    TupleType type = g_103fa81c;
    return Tuple::MakePhysReg(2, type);
}

// The same without the argument that nobody reads. The linker keeps one copy of the two.
Tuple *md_create_this_reg()
{
    TupleType type = g_103fa81c;
    return Tuple::MakePhysReg(2, type);
}

// Tuple for the scratch thunk register (register 1).
// @ 0x101b3810 forced frame align pad
// the call); no local of this source makes the build reserve one
Tuple *__fastcall md_create_scratch_thunk_reg()
{
    TupleType type = g_103fa81c;
    return Tuple::MakePhysReg(1, type);
}
