// rgnmd.obj: region exception recognition.

#include "tuple.h"

// The tuple at 0x28 of a tuple, read through an assertion as before. The shared definition names it `branches`.
static __forceinline Tuple *Read_sym(Tuple *p)
{
    __assume(p != 0);
    return p->branches;
}

struct tagREGION {
    char field_0[8];
    Tuple *first;                                      // 8
    char field_c[0x2c - 0xc];
    unsigned char flags;                               // 2c
};

// @ 0x10253890 forced shrinkwrap off; reg t237 esi
int RgnMdIsExcept1(tagREGION *r)
{
    if (r->flags & 3)
        return 0;
    Tuple *t = r->first->next;
    if (t->opcode_u32 == 0x13b && t->src->kind == 7 && t->dst->kind == 1 && Read_sym(t->dst)->field_20_u32 == 0x11
        && t->src->value == 1)
        return t->next->opcode_u32 == 0x574 && t->next->src->branches == Read_sym(t->dst);
    return 0;
}
