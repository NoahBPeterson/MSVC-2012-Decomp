// build: ltcg
// Moving the body of an assumption tuple out of the main instruction stream.
#include "tuple.h"
#include "func.h"

extern TupleType g_103e7a9c;

struct FuncRec {
    char pad_0[0x1c];
    Tuple *first;
};
struct FuncPart {
    char pad_0[0x20];
    Tuple *end;
};
struct FuncSlots {
    FuncRec *rec;
    FuncPart *part;
};
void __fastcall SduMoveTreeBefore(Tuple *a, Tuple *b);

// Tuple::Remove never reads its second argument: with its body here the link leaves edx alone at the call.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// GetListTail touches only eax and ecx: with its body here the link may push the next call's argument before it.
__declspec(noinline) Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    return tail;
}

// @ 0x100525e0 forced 0,1,2,7,8,3,4,6,5
void __fastcall ItfOutlineAssumptions(tagFUNC *func)
{
    TupleType ty = g_103e7a9c;
    Tuple *e = Tuple::MakeExcept(0x4f6, ty);
    FuncSlots *slots = (FuncSlots *)func->graph;
    Tuple *end = slots->part->end;
    Tuple *t = slots->rec->first->next;
    if (t != end) {
        Tuple *stop = end;
        do {
            Tuple *next = t->next;
            if (t->opcode == 0x58d) {
                Tuple *setters = (Tuple *)t->field_3c;
                if (!setters) {
                    Tuple::Remove(t, 0);
                } else {
                    Tuple *body = t->prev;
                    Tuple *tail = Tuple::GetListTail(setters);
                    Tuple::InsertListAfter(tail, e, 0);
                    SduMoveTreeBefore(e, body);
                    Tuple::Unlink(e);
                }
            }
            t = next;
        } while (t != stop);
    }
    Tuple::Free(e);
}
