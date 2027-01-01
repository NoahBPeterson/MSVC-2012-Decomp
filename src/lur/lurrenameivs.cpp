// Renames the induction variables of an unrolled copy so that it adds its own multiple of the step.
#include "loop.h"
#include "block.h"
#include "tuple.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagEDGE;
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
int LurCanRenameSecondaryIV(tagSEC *iv);
Tuple *LurRenameInstr(Tuple *t, Tuple *variable, int copy, __int64 step);
// @ 0x1008a910 forced 0,1,2,3,4,5,6,7,8,9,21,22,10,11,12,13,20,14,15,17,18,19,23,16
void LurRenameIvs(tagLOOP *loop, Tuple *first, int copy)
{
    tagLUR *info = loop->info;
    if (info && copy > 0) {
        Tuple *variable = info->variable;
        if (variable) {
            __int64 step = *(__int64 *)&info->primary->field_28;
            for (Tuple *t = first; t; t = t->next)
                if (t->flags & 1)
                    LurRenameInstr(t, variable, copy, step);
        }
    }
    for (tagSEC *iv = loop->secondary; iv; iv = iv->next)
        if (LurCanRenameSecondaryIV(iv) && (!iv->field_10 || copy)) {
            Tuple *stepLeaf = iv->step;
            Tuple *variable = iv->variable;
            __int64 step = *(__int64 *)&stepLeaf->field_28;
            for (Tuple *t = first; t; t = t->next)
                if (t->flags & 1) {
                    if (iv->before)
                        LurRenameInstr(t, variable, copy + 1, step);
                    else
                        LurRenameInstr(t, variable, copy, step);
                }
        }
}
