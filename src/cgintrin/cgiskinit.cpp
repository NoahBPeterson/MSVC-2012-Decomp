// Expands SKINIT, whose one operand is in a fixed register and which reads and writes all memory.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5c4;
extern TupleType g_103fa5ec;
extern TupleType g_103fa608;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
// @ 0x1024ef00 forced frame align pad
Tuple *CgiSkinit(Tuple *t, Tuple **args)
{
    Tuple *operand = CgiLoadPrecolored(1, g_103fa5c4, args[0], t);
    Tuple *instr = Tuple::MakeUnary(0x221, g_103fa5ec, Tuple::MakePhysReg(0x161, g_103fa608), operand, Tuple::InsertAfter, t);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
        Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    }
    return instr;
}
