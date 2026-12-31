// Building the value a loop's induction variable starts from.
#include "tuple.h"
#include "context.h"

// The pool argument of Tuple::Copy is a tagMEMPOOL enum in the public symbol, not the int of the shared header.
enum tagMEMPOOL { MP_HEAP = 0 };



struct tagLOOP;
unsigned char __fastcall GoptCopyPropagation(Tuple *t);

struct LoopInfo {
    char pad[0x50];
    int value;
};
struct Loop {
    char pad[0x10];
    LoopInfo *info;
};

// @ 0x101597f0 exact
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop)
{
    Tuple *block = Tuple::MakeBlock();
    Tuple *u = Tuple::MakeUnary(0x510, t->type, t, t, Tuple::InsertListAfter, block);
    CContext *state = &tlsContext;
    __assume(state != 0);
    ((int &)state->available) = ((Loop *)loop)->info->value;
    GoptCopyPropagation(u);
    Tuple *src = u->src;
    __assume(src != 0);     // Invented: with it, the state's address gets the original's register.
    Tuple *copy = Tuple::Copy(src, MP_HEAP);
    Tuple::Free(block);
    Tuple::Free(u);
    return copy;
}
