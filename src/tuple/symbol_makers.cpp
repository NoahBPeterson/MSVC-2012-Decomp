#include "symbol.h"
#include "tuple.h"
extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeTmpVar(TupleType);
tagSYM *HshEnter(unsigned long, TupleType, Tuple *, Tuple *);

// @ 0x10103340 exact
Tuple *Tuple::MakeUserVar(tagSYMBOL *symbol)
{
    tagSYM *s = SymMakeUserVar(symbol);
    unsigned long opcode = SymExtractOpcode[s->storage];
    return MakeSym(opcode, s->type, s);
}

// @ 0x100cec10 forced frame align pad
Tuple *Tuple::MakeTmpVar(TupleType type)
{
    tagSYM *s = SymMakeTmpVar(type);
    return MakeSym(0x4fc, type, s);
}

// @ 0x100cf2b0 forced frame align pad
Tuple *Tuple::MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b)
{
    tagSYM *s = HshEnter(op, type, a, b);
    return MakeSym(0x4fc, type, s);
}
