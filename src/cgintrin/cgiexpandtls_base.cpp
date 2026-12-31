// Expands the thread's TLS base into a load from fs:[0x58], marked as not to be moved unless fibers are generated.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
// @ 0x1024a0e0 exact
Tuple *CgiExpandTLS_Base(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst)
        return t->next;
    Tuple *base = Tuple::MakeIndir(0x504, ((TupleType &)tlsContext.pointerType), 0, 0x58, 0, 0, 2, 0xff);
    unsigned flags = (unsigned)base->block & ~0x400 | 0x1800;
    *(unsigned *)&base->block = flags;
    if (!GenFiber.value)
        *(unsigned *)&base->block = flags | 0x200;
    return Tuple::MakeUnary(0x13b, ((TupleType &)tlsContext.pointerType), dst, base, Tuple::InsertBefore, t);
}
