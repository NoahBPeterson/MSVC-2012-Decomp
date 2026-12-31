// build: /Oy
// Symbol-store lowering in lowerw.obj.
#include "symbol.h"
#include "tuple.h"
extern TupleType g_103f99c4;
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
Tuple *WvmMakeInstr(unsigned long, TupleType);

// @ 0x100eb240 forced 0,1,5/2,3,4; reg sym edx
void __fastcall WvmLoStoreSym(Tuple *t)
{
    unsigned opcode = t->opcode - 0x4fc; // Preserve the subtract before the branch.
    tagSYM *sym = t->sym;
    TupleType type = t->type;
    if (!opcode) {
        opcode = sym->kind == 5 ? 0x5db : 0x5ce;
        WvmMakeUnary(opcode, type, t);
    } else {
        if (t->operandFlags & 0x100)
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeUnary(0x694, type, t);
    }
}
