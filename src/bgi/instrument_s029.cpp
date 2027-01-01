// build: ltcg
// ShouldNotInstrument (bgi.obj): which functions the buffer checks leave alone. The whole-program link knows that
// HasEmptyBody only uses eax, so the function and its flags stay in ecx and edx over the call.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"


enum { };





// The real body (bgi/functions.cpp, 0x101c6dd0).
__declspec(noinline) int HasEmptyBody(tagFUNC *func)
{
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return 0;
    }
    return 1;
}

// The tests stand in separate ifs: in one condition the compiler puts the two bits of symbol->flags into one test.
// @ 0x101c8e30 exact
int ShouldNotInstrument(tagFUNC *func)
{
    if ((func->flags & 0x10000) || HasEmptyBody(func))
        return 1;
    if ((func->symbol->flags & 0x40000000) || (func->symbol->field_5c & 0x2000000))
        return 1;
    if (func->symbol->flags & 0x400)
        return 1;
    if (func->flags & 0x40)
        return 1;
    return 0;
}
