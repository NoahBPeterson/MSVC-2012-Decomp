#include "symbol.h"
#include "tuple.h"

// Makes a call whose result goes into a new temporary register.
// @ 0x101ac330 exact
Tuple *Tuple::MakeTmpCall(unsigned long, TupleType type, Tuple *callee, unsigned char convention, void (*insert)(Tuple *, Tuple *),
                          Tuple *where)
{
    Tuple *tmp = MakeTmpReg(type);
    Tuple *call = MakeCall(0x545, type, tmp, callee, convention, insert, where);
    tmp->sym->def = call;
    return call;
}
