// Creates the two locals that bracket alloca blocks and initializes them at the function's entry.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
enum tagMEMPOOL { POOL_0 };
struct tagSYMTAB;
struct tagFUNC { char field_0[0x18]; tagSYMTAB *symtab; };
Tuple *FirstInstruction(tagFUNC *);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char, int);
void InsertSecuritySideEffect(tagFUNC *, Tuple *);
// @ 0x101c70e0 forced conv ?InsertSecuritySideEffect@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; reg t275 esi
void InitializeAllocaSymbols(tagFUNC *fn, Tuple **low, Tuple **high)
{
    Tuple *first = FirstInstruction(fn);
    Tuple *var = Tuple::MakeUserVar(newnametabwithname("__$guard_sumalloca", fn->symtab, 2, 8, 1, POOL_0, 1, 0, 0, 1));
    tagSYMTAB *symtab = fn->symtab;
    *high = var;
    *low = Tuple::MakeUserVar(newnametabwithname("__$guard_lastalloca", symtab, 3, 8, 1, POOL_0, 1, 0, 0, 1));
    InsertSecuritySideEffect(fn, Tuple::MakeUnary(0x510, (*low)->type, *low, Tuple::MakeIntConst((*low)->type, 0), Tuple::InsertBefore, first));
    InsertSecuritySideEffect(fn, Tuple::MakeUnary(0x510, (*high)->type, *high, Tuple::MakeIntConst((*high)->type, -8), Tuple::InsertBefore, first));
}
