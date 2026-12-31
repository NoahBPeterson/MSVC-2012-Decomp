// Replacing a register operand by an immediate in the global-register pass.
#include "symbol.h"
#include "tuple.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };




enum { KIND_INT_CONST = 7 };

// @ 0x1019c650 forced 0,1,3,2
Tuple *__fastcall GrgChangeRegToImmed(Tuple *instr, Tuple *old, tagSYM *sym)
{
    Tuple *op = sym->operand;
    Tuple *repl;
    if (op->kind == KIND_INT_CONST)
        repl = Tuple::MakeIntConst(old->type, op->value);
    else
        repl = Tuple::Copy(op, MEMPOOL_DEFAULT);
    return Tuple::ReplaceSrc(instr, old, repl);
}
