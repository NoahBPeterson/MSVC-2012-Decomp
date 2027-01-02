struct LabelSym {
    char field_0[0x35];
    unsigned char kind;
};
class Tuple;
#include "tuple.h"

// 1 for the label of an annotation and for the pragma that refers to one.
// @ 0x10181810 forced 0,2,6,7,1,5,3,4
int Tuple::IsAnnotation(Tuple *t)
{
    LabelSym *label;
    if (t->kind == 0x1a)
        label = (LabelSym *)t->label;
    else if (t->kind == 0x16 && t->opcode == 0x59e)
        label = (LabelSym *)t->field_28;
    else
        return 0;
    return label->kind == 0x5a;
}
