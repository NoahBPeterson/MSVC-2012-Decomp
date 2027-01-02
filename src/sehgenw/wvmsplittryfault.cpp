// Splits a try at a fault, re-pointing the tuples between at the new try and repeating for enclosing tries.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class Tuple;
#include "tuple.h"
struct tagFUNC;
struct EhScope { char field_0[0x1c]; Tuple *begin; char field_20[0x14]; tagFUNC *func; Tuple *tryTuple; };
struct EhLink { int field_0; EhScope *scope; int field_8[2]; EhScope *outer; };
Tuple *WvmEhMakeTryForFault(Tuple *);
Tuple *WvmEhMakeFault(tagFUNC *, Tuple *);
int WvmTryEnclosedBy(Tuple *, Tuple *);
// @ 0x10183ea0 forced 0,1,7,2,4,5,6,8,10,3/9
void WvmSplitTryFault(Tuple *at, Tuple *bound, Tuple *fault)
{
    do {
        Tuple *outer = ((EhLink *)fault->dst_3c)->outer->tryTuple;
        Tuple *newTry = WvmEhMakeTryForFault((Tuple *)fault->field_2c);
        Tuple *newFault = WvmEhMakeFault(((EhLink *)outer->dst_3c)->scope->func, newTry);
        for (Tuple *p = at->prev; p != fault; p = p->prev) {
            if (p->opcode == 0x58a) {
                p->field_2c = (int)newTry;
                p = ((EhLink *)p->dst_3c)->scope->begin;
            }
            if (p->flags & 1)
                p->field_2c = (int)newTry;
        }
        Tuple::InsertBefore(fault, newTry);
        Tuple::Unlink(fault);
        Tuple::InsertBefore(Tuple::FindNextInstr(at), fault);
        Tuple::InsertAfter(Tuple::FindPrevInstr(at), newFault);
        fault = (Tuple *)fault->field_2c;
    } while (fault && !WvmTryEnclosedBy((Tuple *)bound->field_2c, fault));
}
