// Replacing a register operand by an immediate in the global-register pass.
#include "tuple.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };



struct tagSYM {
    char pad_0[0x2c];
    Tuple *operand;                             // 0x2c
};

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
