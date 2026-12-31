// Probe temporary variables, from pogo.obj.
#include "tuple.h"
#include "symbol.h"

// TupleType is passed by value with a copy constructor, so the compiler
// builds the argument in a stack temporary and passes its address
// (see docs/codegen.md on CreateRestrictUserVarDef).

// The symbol a probe temporary is attached to.
struct tagPogoTmpSymbol {
    unsigned char field_0[0xa];
    unsigned char flags_a;
};


extern TupleType g_103fa1f4;                        // the default temporary type

// @ 0x102054d0 exact
Tuple *__fastcall PogoMakeProbeTmpVar(TupleType param)
{
    (void)param;
    Tuple *t = Tuple::MakeTmpVar(g_103fa1f4);
    t->sym->flags_a |= 4;
    return t;
}
