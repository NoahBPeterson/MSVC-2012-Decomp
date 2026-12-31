#include "symbol.h"
#include "tuple.h"
unsigned long MapOpcode(unsigned long opcode);
extern const unsigned long SymExtractOpcode[];

// Turns an operand into a direct use of its symbol.
// @ 0x100ce350 exact
Tuple *Tuple::ChangeToSym(Tuple *t)
{
    t->field_28 = 0;
    SetKind(t, 2);
    t->opcode = MapOpcode(SymExtractOpcode[t->sym->storage]);
    return t;
}
