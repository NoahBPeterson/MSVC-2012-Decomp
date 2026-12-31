// Lowers a switch: a switch on the value, then one numbered branch per target.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
struct tagFUNC;
struct tagLABELOFFSETLIST;
extern TupleType g_103fa180;
extern TupleType g_103fa184;
Tuple *MSILLoweredBranch(unsigned long, Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *);
// @ 0x101ff400 exact
Tuple *MSILLoweredSwitch(Tuple *targets, Tuple *where, tagFUNC *func, unsigned offset, tagLABELOFFSETLIST *labels)
{
    int n = 0;
    for (Tuple *t = targets; t; t = t->next)
        n++;
    Tuple *sw = Tuple::MakeUnaryNoDst(0x66e, g_103fa180, Tuple::MakeIntConst(g_103fa184, n), Tuple::InsertBefore, where);
    while (n > 0) {
        Tuple *target = targets;
        targets = targets->next;
        Tuple *branch = MSILLoweredBranch(0x66f, target, where, offset, labels);
        Tuple::AppendSrc(branch, Tuple::MakeIntConst(g_103fa184, n));
        n--;
    }
    return sw;
}
