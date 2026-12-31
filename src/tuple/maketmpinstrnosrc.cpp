// tuple.obj: a temporary instruction that has no source of its own.
#include "symbol.h"
#include "tuple.h"




// The symbol as the tuple makers read it.

// Makes a temporary of the type, then the instruction that defines it, and puts the instruction at the head
// of the temporary's list.
// @ 0x1014d2c0 forced frame align pad
// would go (push ecx before push ebx, pop ecx after it); this build saves three registers and has no slot
Tuple *Tuple::MakeTmpInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *fill)(Tuple *, Tuple *), Tuple *extra)
{
    Tuple *reg = MakeTmpReg(type);
    Tuple *instr = MakeInstrNoSrc(op, type, reg, fill, extra);
    reg->sym->def = instr;
    return instr;
}
