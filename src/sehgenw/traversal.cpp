#include "block.h"
#include "tuple.h"

struct _eh_info {
    char field_0[0x18];
    int previousState;
};
_eh_info *get_ehinfo(int);

// @ 0x10182aa0 exact
int WvmEhReachable(int state, int target)
{
    while (state > target)
        state = get_ehinfo(state)->previousState;
    return target == state;
}

// @ 0x10183e80 forced 0,1,3,4,2~,5,6
int WvmTryEnclosedBy(Tuple *inner, Tuple *outer)
{
    while (inner) {
        if (inner == outer)
            break;
        inner = (Tuple *)inner->field_2c;
    }
    if (!inner)
        return 0;
    return 1;
}

// @ 0x10183a40 forced 0,5,1,2,6,3,4
Tuple *ExceptPrevInstrOrLab(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x54d)
            break;
        if (t->kind == KIND_LABEL)
            break;
    }
    return t;
}

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};
#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x3b];
    int ehState;
};
#pragma pack(pop)

// @ 0x10182bd0 forced 0,1,2,3,4,6,7,5
void WvmEhgSetUnknownEhState(tagFUNC *func)
{
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            t->field_2c = -2;
        if (t->kind == KIND_LABEL)
            ((LabelInfo *)t->field_2c)->ehState = -2;
    }
}
