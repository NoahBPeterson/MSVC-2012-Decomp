// Expands LIDT and SIDT: the descriptor in memory is the source of the one and the result of the other.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5e8;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *CgiGenIndirectionResult(Tuple *, TupleType, Tuple *, int);
// @ 0x1024b430 exact
Tuple *CgiLidtSidt(Tuple *t, unsigned long opcode, Tuple **args)
{
    Tuple *descriptor = CgiGenIndirectionResult(args[0], g_103fa5e8, t, 1);
    Tuple *instr = Tuple::MakeInstr(opcode, g_103fa5e8, Tuple::InsertBefore, t);
    if (opcode == 0x11a)
        Tuple::AppendSrc(instr, descriptor);
    else
        Tuple::AppendDst(instr, descriptor);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
        Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    }
    return instr;
}
