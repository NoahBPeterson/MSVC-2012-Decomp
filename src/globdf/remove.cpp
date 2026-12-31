// build: ltcg
// globdf.obj: removing assertion and artificial-assignment tuples.
#include "tuple.h"


struct tagFUNC {
    char field_0[8];
    void *field_8;
};

struct GdfRemoveHead {
    void *field_0;                // 0
    void *field_4;                // 4
};

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int n)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    Tuple *next = t->next;
    next->prev = prev;
    Tuple::Free(t);
}

// @ 0x1009c020 forced 0,1,3,4,2; shrinkwrap off
void GdfRemoveArtificialAssigns(tagFUNC *func)
{
    GdfRemoveHead *node = (GdfRemoveHead *)func->field_8;
    Tuple *end = *(Tuple **)((char *)node->field_4 + 0x20);
    Tuple *t = *(Tuple **)((char *)node->field_0 + 0x1c);
    t = t->next;
    for (;;) {
        if (t == end)
            break;
        Tuple *next = t->next;
        if (t->field_25 == 1)
            Tuple::Remove(t, 0);
        t = next;
    }
}

// @ 0x1009bfd0 forced 0,1,3,4,2; frame align on; reg t165 eax; reg t166 edx
void GdfRemoveAssertions(tagFUNC *func)
{
    GdfRemoveHead *node = (GdfRemoveHead *)func->field_8;
    Tuple *end = *(Tuple **)((char *)node->field_4 + 0x20);
    Tuple *t = *(Tuple **)((char *)node->field_0 + 0x1c);
    Tuple *next;
    for (t = t->next; t != end; t = next) {
        next = t->next;
        if (t->field_25 == 2) {
            t->prev->next = next;
            t->next->prev = t->prev;
            Tuple::Free(t);
        }
    }
}
