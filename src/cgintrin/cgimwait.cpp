// Expands mwait with its two operands in their fixed registers.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5e4;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
void CgiTransferPAS(Tuple *, Tuple *);
// @ 0x1024da40 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7
Tuple *CgiMwait(Tuple *t, Tuple **const args)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    Tuple *hints = CgiLoadPrecolored(2, ((TupleType &)state->pointerType), args[0], t);
    Tuple *extensions = CgiLoadPrecolored(1, g_103fa5e4, args[1], t);
    Tuple *instr = Tuple::MakeMultiSrc(0x168, g_103fa5e4, hints, extensions, 0, 0, 0, 0, t);
    CgiTransferPAS(instr, t);
    return instr;
}
