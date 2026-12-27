// interf.obj: place inline-assumption markers around a call tree.
#include "internal.h"

extern TupleType g_103e7a9c;
void SduMoveTreeBefore(Tuple *where, Tuple *t);

struct MarkerOwner { char pad_0[0x1c]; Tuple *first; };
struct FuncOuter { MarkerOwner *owner; };
struct tagFUNC { char pad_0[8]; FuncOuter *outer; };

// @ 0x10052570 forced 0,1,2,8,9,3,6,4,7,5
void __fastcall ItfInlineAssumptions(tagFUNC *func)
{
    for (Tuple *m = func->outer->owner->first; m; m = m->next) {
        if (m->opcode != 0x58d)
            continue;
        Tuple *tail = Tuple::GetListTail(m->inlineList);
        while (tail && tail->opcode != 0x58e)
            tail = tail->prev;
        TupleType type;
        type.bits = (unsigned)g_103e7a9c.bits;
        Tuple *except = Tuple::MakeExcept(0x58d, type);
        Tuple::InsertBefore(m, except);
        SduMoveTreeBefore(m, tail);
    }
}
