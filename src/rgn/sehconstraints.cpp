#include "tuple.h"

extern TupleType g_103f3360;

struct FuncListHead {
    int field_0;
    Tuple *first;
};
struct FuncPart0 {
    int field_0[7];
    FuncListHead *head;
};
struct FuncPart4 {
    int field_0[8];
    Tuple *end;
};
struct FuncInner {
    FuncPart0 *field_0;
    FuncPart4 *field_4;
};
struct tagFUNC {
    void *field_0;
    int field_4;
    FuncInner *field_8;
};

// @ 0x101e4550 exact
void __fastcall RgnSehOptConstraints(tagFUNC *func)
{
    Tuple *end = func->field_8->field_4->end;
    Tuple *t = func->field_8->field_0->head->first;
    while (t != end) {
        Tuple *next = t->next;
        if (t->opcode == 0x54a) {
            Tuple *except = Tuple::MakeExcept(0x576, g_103f3360);
            // Insert after the tuple referenced through the SEH record at src->field_24 + 0x37.
            Tuple::InsertAfter(*(Tuple **)((char *)t->src->field_24 + 0x37), except);
        }
        t = next;
    }
}
