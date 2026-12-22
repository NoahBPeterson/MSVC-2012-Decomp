#include "tuple.h"
struct tagSYM {
    int field_0[3];
    tagSYM *base, *next;
    char field_14[0x28];
    Tuple *store;
};
struct tagBLOCK {
    char field_0[0x20];
    Tuple *end;
    char field_24[0x88];
    struct Loop *loop;
};
struct Loop {
    char field_0[0x18];
    tagBLOCK *tail;
    char field_1c[0x30];
    unsigned flags;
};
tagSYM *ItfSimplePasIndex(unsigned);

// @ 0x1017a060 forced 0,2,3,5,6,7,8,16,17,24,1,18,19,10,13,14,15,21,9,20,11,12,4,22,23,25,26,27,28; counts entry=1000 bi@17.0=0:0:0 fill; speed off
void MscAvoidBackArcStoreForwardStall(Tuple *t, unsigned position)
{
    while (t->kind != KIND_BLOCK)
        t = t->prev;
    Loop *loop = ((tagBLOCK *)t->field_28)->loop;
    if (!loop || (loop->flags & 1))
        return;
    int count = 0;
    Tuple *end = loop->tail->end->prev;
    if (!(end->flags & TUPLE_IS_INSTR))
        return;
    Tuple *p = end;
    for (;;) {
        if (!(p->flags & TUPLE_IS_INSTR))
            break;
        unsigned char kind = p->kind;
        __assume(kind <= 0xff);
        if (kind == 14 || ++count > 200)
            break;
        p = p->prev;
    }
    if (!(p->flags & TUPLE_IS_INSTR))
        p = p->next;
    for (; p != end; p = p->next) {
        Tuple *dst = p->dst;
        if (!dst)
            continue;
        if (dst->kind == 2) {
            dst->sym->store = p;
            dst->ud_link = (Tuple *)position;
        } else if (dst->kind == 6) {
            tagSYM *sym = ItfSimplePasIndex(dst->field_28);
            if (sym)
                for (tagSYM *s = sym->base; s; s = s->next)
                    s->store = 0;
        }
    }
}
