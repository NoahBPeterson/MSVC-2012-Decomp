// Expands a virtual-machine instruction with one register operand, which reads and writes all memory.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5e8;
extern TupleType g_103fa5ec;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
// @ 0x1024f8c0 exact
Tuple *CgiVmInstr(Tuple *t, unsigned long opcode, Tuple **args)
{
    Tuple *operand = CgiLoadPrecolored(1, g_103fa5e8, args[0], t);
    Tuple *instr = Tuple::MakeUnaryNoDst(opcode, g_103fa5ec, operand, Tuple::InsertAfter, t);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
        Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    }
    return instr;
}
