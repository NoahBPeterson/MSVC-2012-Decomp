// Inserts a compare of an index against its limit and a branch to the range-check failure before a tuple.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC;
enum tagMEMPOOL { POOL_0 };
extern TupleType g_103e79a4;
Tuple *BreakSDSU(Tuple *);
tagSYMBOL *newlabel();
Tuple *RangeCheckFailInstruction(Tuple *, Tuple *);
void HandlePogo(Tuple *);
// @ 0x101c7780 exact
int InsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *index, __int64 limit)
{
    Tuple *at = BreakSDSU(t);
    unsigned char kind = index->kind;
    if (kind != 0 && kind < 0x20) {
        Tuple *bound = Tuple::MakeIntConst(g_103e79a4, limit);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(at, label);
        Tuple *fail = RangeCheckFailInstruction(index, label);
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, Tuple::Copy(index, POOL_0), bound, Tuple::InsertBefore, fail);
        HandlePogo(Tuple::MakeBranch(0x546, 5, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
        return 1;
    }
    return 0;
}
