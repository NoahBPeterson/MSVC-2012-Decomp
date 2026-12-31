#include "symbol.h"
#include "tuple.h"
extern const unsigned long SymExtractOpcode[];

// A symbol operand with the opcode its storage class asks for and its own type.
// @ 0x1016c050 exact
Tuple *Tuple::MakeSymSimple(tagSYM *sym)
{
    return MakeSym(SymExtractOpcode[sym->storage], sym->type, sym);
}
