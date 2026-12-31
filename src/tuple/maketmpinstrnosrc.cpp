// tuple.obj: a temporary instruction that has no source of its own.
#include "tuple.h"


struct tagSYM;


// The symbol as the tuple makers read it.
struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;                               // 0x18: heads the list of tuples that define the symbol
};

// Makes a temporary of the type, then the instruction that defines it, and puts the instruction at the head
// of the temporary's list.
// @ 0x1014d2c0 forced frame align pad
// would go (push ecx before push ebx, pop ecx after it); this build saves three registers and has no slot
Tuple *Tuple::MakeTmpInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *fill)(Tuple *, Tuple *), Tuple *extra)
{
    Tuple *reg = MakeTmpReg(type);
    Tuple *instr = MakeInstrNoSrc(op, type, reg, fill, extra);
    reg->sym->field_18 = instr;
    return instr;
}
