// build: ltcg
// The code generator's copy of the vectorizer's opcode table.
#include "tuple.h"

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long key, TupleType type, int x, ISA_AVAILABILITY isa) const;
    unsigned short match(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY isa) const;
};

// The code for the key, with the availability asked for.
// @ 0x10174970 exact
unsigned short VectorOpcodeTable::match(unsigned long key, TupleType type, int x, ISA_AVAILABILITY isa) const
{
    return match(key, type, type, x, isa);
}

// A stand-in for the five-argument match, whose file holds the lookup's stand-in. The whole-program link
// must see that neither reads the table object or the availability it is given, as in the original: the
// caller then uses ecx as a scratch register instead of keeping `this` in it for the call.
__declspec(noinline) unsigned short VectorOpcodeTable::match(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY isa) const
{
    ISA_AVAILABILITY avail = ISA_NONE;
    return (unsigned short)(key + type.bits + type2.bits + x + avail);
}
