// Whether the loop's induction variable may wrap around before the loop ends.
#include "loop.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
struct tagPROBEINFO;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };

struct tagREF { int field_0; tagREF *next; int field_8; int field_c; Tuple *instr; };
bool LurIVMayOverflow(tagLOOP *, unsigned char, Tuple *, Tuple *, Tuple *);
int LurLinearTest(tagLOOP *, Tuple *, __int64 *);
// @ 0x1004a470 forced 0,1,11,2,3,4,5,6,7,8,10,9; frame align pad; reg _overflows$1 bh; prio _condition$1 first; reg t240 eax
bool LurIVMayOverflow(tagLOOP *loop, Tuple *iv)
{
    if ((iv->type.bits & 0x1f000) == 0x1000)
        return false;
    bool overflows = true;
    Tuple *branch = Tuple::FindPrev(loop->tail->last, 0x11);
    tagREF *ref = (tagREF *)branch->field_3c;
    if (ref && !ref->next) {
        unsigned char condition = branch->condition & 0x1f;
        if (!loop->lur) {
            __int64 step;
            LurLinearTest(loop, ref->instr, &step);
        }
        if (loop->lur && (!Tuple::CmpLeafs(iv, loop->lur->induction) || !Tuple::CmpLeafs(iv, loop->lur->increment->dst)))
            overflows = LurIVMayOverflow(loop, condition, loop->lur->first, loop->lur->limit, loop->lur->step);
    }
    return overflows;
}
