// Renames the induction variables of an unrolled copy so that it adds its own multiple of the step.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagLOOP;
struct tagEDGE;
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagEDGE *preds;
    char field_c[0x10];
    Tuple *first;
    Tuple *last;
};
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
struct tagLOOPINFO {
    int field_0;
    char field_4[0x40];
    Tuple *primary;         // 0x44
    Tuple *variable;        // 0x48
    char field_4c[0x10];
    tagTUPLIST *modified;   // 0x5c
};
struct tagSEC;
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *child;
    int field_8;
    int field_c;
    tagBLOCK *entry;        // 0x10
    tagBLOCK *head;         // 0x14
    tagBLOCK *tail;         // 0x18
    char field_1c[0x24];
    tagLOOPINFO *info;      // 0x40
    tagSEC *secondary;      // 0x44
    int field_48;
    unsigned char flags;    // 0x4c
};
struct tagSEC {
    Tuple *variable;
    Tuple *step;
    int field_8;
    int before;
    int field_10;
    tagSEC *next;
};
int LurCanRenameSecondaryIV(tagSEC *iv);
Tuple *LurRenameInstr(Tuple *t, Tuple *variable, int copy, __int64 step);
// @ 0x1008a910 forced 0,1,2,3,4,5,6,7,8,9,21,22,10,11,12,13,20,14,15,17,18,19,23,16
void LurRenameIvs(tagLOOP *loop, Tuple *first, int copy)
{
    tagLOOPINFO *info = loop->info;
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
