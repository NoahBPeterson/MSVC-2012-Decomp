// build: ltcg
// globlopt.obj: LoptScratchClear with Tuple::Remove's body for the whole-program link (pass 10, rule A' for Remove).
#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    char field_d[0xb];
    Tuple *prev;              // 0x18
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall Free(Tuple *t);
};

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x1015bbb0 forced 0,1,3,4,2; frame align pad
void LoptScratchClear()
{
    for (Tuple *t = tlsContext.tls_ddec; t; ) {
        Tuple *next = t->next;
        if (t->kind == 0x19) {
            // a block tuple is kept on the list
        } else {
            Tuple::Remove(t, 0);
        }
        t = next;
    }
}

// @ 0x10160ba0 forced 0,1,3,4,2; frame align pad
void LoptCalcClear()
{
    Tuple *t = tlsContext.calcBegin;
    if (!t)
        return;
    while (t) {
        Tuple *next = t->next;
        if (t->kind != 0x19)
            Tuple::Remove(t, 0);
        t = next;
    }
}
