// Builds the null check around a C++ pointer conversion and gives the branch that skips it.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC;
tagSYMBOL *funcnewlabel(tagFUNC *);
// @ 0x1008b990 forced 0,1,3/2
Tuple *MscCxxGenChkHelper(tagFUNC *func, Tuple *src, Tuple *dst, int notNull, Tuple *where)
{
    Tuple *result;
    Tuple *skip = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *done = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, src->type, src, Tuple::MakeIntConst(src->type, 0), Tuple::InsertBefore, where);
    if (notNull) {
        Tuple::MakeBranch(0x546, 1, skip, cmp->dst, cmp, Tuple::InsertBefore, where);
        result = Tuple::MakeBranch(0x547, 0, done, 0, 0, Tuple::InsertBefore, where);
        Tuple::InsertBefore(where, skip);
        Tuple::MakeUnary(0x510, dst->type, dst, Tuple::MakeIntConst(dst->type, 0), Tuple::InsertBefore, where);
    } else {
        Tuple::MakeBranch(0x546, 2, skip, cmp->dst, cmp, Tuple::InsertBefore, where);
        Tuple::MakeUnary(0x510, dst->type, dst, Tuple::MakeIntConst(dst->type, 0), Tuple::InsertBefore, where);
        Tuple::MakeBranch(0x547, 0, done, 0, 0, Tuple::InsertBefore, where);
        Tuple::InsertBefore(where, skip);
        result = done;
    }
    Tuple::InsertBefore(where, done);
    return result;
}
